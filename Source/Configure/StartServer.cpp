#include "Authorization/SourceWriteAuthorization.h"
#include "Configure/GenerateWebsite.h"
#include "Delete/DeleteCodeFragment.h"
#include "Delete/DeleteDocumentation.h"
#include "Delete/DeleteSymbols.h"
#include "Read/FindReferences.h"
#include "Read/ReadDefinition.h"
#include "Read/ReadDocumentation.h"
#include "Read/ReadTypeMembers.h"
#include "Write/EditDocumentation.h"
#include "Write/EditFunction.h"
#include "Write/EditSource.h"

#include <json.hpp>
#include <algorithm>
#include <iostream>
#include <map>
#include <memory>
#include <optional>
#include <random>
#include <regex>
#include <stdexcept>

using nlohmann::json;
using namespace WinyunqCodeSytle;

namespace
{
json Tool(std::string name, std::string description, std::initializer_list<const char*> fields)
{
    json properties = json::object();
    for (const auto field : fields)
        properties[field] = {{"type", "string"}};
    if (properties.contains("publish"))
        properties["publish"] = {{"type", "boolean"}, {"description", "Commit and push the generated site to the Documentation branch."}};
    if (properties.contains("target"))
        properties["target"]["description"] =
            "Alias for name. Use a qualified C++ name when the same short name identifies multiple symbols.";
    if (name == "Write")
    {
        properties["fields"] = {{"type", "object"}, {"description", "Doxygen fields to add or update."}};
        properties["signature"] = {{"type", "object"}, {"description", "New name and/or parameter declarations."}};
    }
    if (name == "Delete")
    {
        properties["fields"] = {{"type", "object"}, {"description", "Parameter annotations to remove."}};
        properties["targets"] = {{"type", "array"}, {"items", {{"type", "object"},
            {"properties", {{"name", {{"type", "string"}}}, {"path", {{"type", "string"}}},
                            {"target", properties.at("target")}}}, {"additionalProperties", false}}}};
    }
    return {{"name", std::move(name)}, {"description", std::move(description)},
            {"inputSchema", {{"type", "object"}, {"properties", properties}, {"additionalProperties", false}}}};
}

const json Tools = json::array({
    Tool("Read", "Search for a C++ symbol with query, or inspect a known symbol with name. "
         "Searches are scoped to the active project root.",
         {"name", "query", "target", "path", "view"}),
    Tool("Write", "Write the requested changes to source and return the applied diff. "
         "Call it directly for requested changes. The tool checks write authorization during the call. "
         "Diff entries use zero-based content indexes for removed and added C++ fragments. "
         "For kind=comment, supply only the documentation fields you want to change. "
         "Create a new C++ file under the authorized Source directory with kind=source_file, path and body. "
         "Replace or append an #include directive with kind=include, path, old_code and body. "
         "Change a field type with kind=field_type, path, old_code and body.",
          {"kind", "name", "target", "path", "body", "declaration", "new_name", "part", "old_code"}),
    Tool("Delete", "Omit action to delete a comment or an unreferenced symbol directly. "
         "For a symbol batch, references between symbols in the batch do not block deletion. "
         "Set action=preview to inspect a plan before applying it.",
         {"action", "kind", "name", "target", "path", "old_code", "reason", "plan"}),
    Tool("Configure", "Use action=select_project and project=PATH to select the project for subsequent calls. "
         "Call with no arguments to generate the developer website for the selected project (action=generate_website, "
         "audience=developer by default). Set publish=true to also commit the generated site to the project's "
         "Documentation git branch (documentation.branch in the project configuration) and push it; only differences are committed.",
         {"action", "project", "audience", "publish"})
});

std::string Identifier()
{
    std::random_device random;
    return std::to_string(random()) + "-" + std::to_string(random()) + "-" + std::to_string(random());
}

bool MatchesPath(std::string pattern, const std::string& value)
{
    std::replace(pattern.begin(), pattern.end(), '\\', '/');
    std::string regex;
    for (const char character : pattern)
    {
        if (character == '*')
            regex += ".*";
        else if (character == '?')
            regex += '.';
        else
        {
            if (std::string_view(R"(.^$|()[]{}+\)").find(character) != std::string_view::npos)
                regex += '\\';
            regex += character;
        }
    }
#ifdef _WIN32
    return std::regex_match(value, std::regex(regex, std::regex::icase));
#else
    return std::regex_match(value, std::regex(regex));
#endif
}

struct PendingEdit
{
    std::string Id;
    bool Approval;
    std::vector<SourceEdit> Edits;
};

struct PendingDeletion
{
    std::string Id;
    std::vector<Symbol> Symbols;
    SymbolDeletion Deletion;
};

class WinyunqCodeSytleServer
{
public:
    WinyunqCodeSytleServer(fs::path root, fs::path doxygen, fs::path profile, fs::path approvals)
        : Project(std::make_unique<NativeProject>(std::move(root), std::move(doxygen))), ProfilePath(std::move(profile)),
          ProfileBytes(ProfilePath.empty() ? "{}" : ReadBytes(ProfilePath)), Profile(json::parse(ProfileBytes)),
          ApprovalDirectory(std::move(approvals))
    {
        if (!Profile.is_object())
            throw std::runtime_error("The maintenance profile must be an object.");
        SetActiveProject(Project.get());
        SetActiveProfile(&Profile);
    }

    ~WinyunqCodeSytleServer()
    {
        SetActiveProfile(nullptr);
        SetActiveProject(nullptr);
    }

    json Process(const json& request)
    {
        if (!request.is_object() || request.value("jsonrpc", "") != "2.0" ||
            !request.contains("method") || !request["method"].is_string())
            return Error(nullptr, -32600, "Invalid request.");
        if (!request.contains("id"))
            return nullptr;
        const auto id = request["id"];
        const auto method = request["method"].get<std::string>();
        const auto params = request.value("params", json::object());
        if (!params.is_object() || (!id.is_string() && !id.is_number_integer()))
            return Error(id, -32600, "Invalid request.");
        if (method == "initialize")
        {
            if (params.contains("clientInfo") && !params["clientInfo"].is_object())
                return Error(id, -32602, "clientInfo must be an object.");
            const auto requested = params.value("protocolVersion", "");
            Version = requested == "2024-11-05" || requested == "2025-03-26" || requested == "2025-06-18"
                ? requested : "2025-11-25";
            return Result(id, {{"protocolVersion", Version}, {"capabilities", {{"tools", {{"listChanged", false}}}}},
                               {"serverInfo", {{"name", "WinyunqCodeSytle"}, {"version", "0.1.0"}}}});
        }
        if (method == "ping")
            return Result(id, json::object());
        if (Version.empty())
            return Error(id, -32002, "Initialize first.");
        if (method == "tools/list")
            return Result(id, {{"tools", Tools}});
        if (method != "tools/call")
            return Error(id, -32601, "Unknown method.");
        const auto name = params.value("name", "");
        const auto tool = std::find_if(Tools.begin(), Tools.end(), [&](const json& item) { return item["name"] == name; });
        if (tool == Tools.end())
            return Error(id, -32602, "Unknown tool.");
        try
        {
            const auto arguments = params.value("arguments", json::object());
            if (!arguments.is_object())
                throw std::runtime_error("Expected an arguments object.");
            const auto& properties = (*tool)["inputSchema"]["properties"];
            for (const auto& field : arguments.items())
                if (!properties.contains(field.key()) ||
                    properties.at(field.key()).at("type") != field.value().type_name())
                    throw std::runtime_error("Unsupported argument: " + field.key());
            auto result = Call(name, arguments);
            auto content = json::array();
            if (const auto text = result.find("content"); text != result.end())
            {
                content = std::move(*text);
                result.erase(text);
            }
            if (result.empty())
                return Result(id, {{"content", std::move(content)}});
            if (Version == "2024-11-05" || Version == "2025-03-26")
            {
                content.push_back({{"type", "text"}, {"text", result.dump()}});
                return Result(id, {{"content", std::move(content)}});
            }
            return Result(id, {{"content", std::move(content)}, {"structuredContent", std::move(result)}});
        }
        catch (const std::exception& error)
        {
            return Result(id, {{"isError", true}, {"content", TextContent(error.what())}});
        }
    }

    static json Error(const json& id, int code, const std::string& message)
    {
        return {{"jsonrpc", "2.0"}, {"id", id}, {"error", {{"code", code}, {"message", message}}}};
    }

private:
    static json Result(const json& id, const json& result)
    {
        return {{"jsonrpc", "2.0"}, {"id", id}, {"result", result}};
    }

    static json TextContent(const std::string& text)
    {
        return json::array({{{"type", "text"}, {"text", text}}});
    }

    std::string RelativePath(const fs::path& path) const
    {
        return path.lexically_relative(Project->Root).generic_u8string();
    }

    void Authorize(const fs::path& path)
    {
        const auto relative = RelativePath(Project->Resolve(path));
        const auto extension = path.extension().string();
        if (relative.rfind("Source/", 0) != 0 ||
            std::string_view("|.cpp|.cc|.cxx|.h|.hh|.hpp|.hxx|.inl|").find("|" + extension + "|") == std::string_view::npos)
            throw std::runtime_error("The target must be C++ source under Source.");
        if (ProfilePath.empty())
        {
        SourceAuthorization.Require(Project->Root);
            return;
        }
        if (Profile.value("mode", "") != "maintain" || ReadBytes(ProfilePath) != ProfileBytes)
            throw std::runtime_error("A current maintain profile is required.");
        if (Profile.value("require_validation", false) ||
            (Profile.contains("validation") && !Profile["validation"].empty()) ||
            (Profile.contains("pinned_files") && !Profile["pinned_files"].empty()) ||
            (Profile.contains("forbid_added_tokens") && !Profile["forbid_added_tokens"].empty()))
            throw std::runtime_error("This profile requires checks unavailable in the native backend.");
        for (const auto& pattern : Profile.value("code_paths", std::vector<std::string>{}))
            if (MatchesPath(pattern, relative))
                return;
        throw std::runtime_error("The source path is outside the maintain profile.");
    }

    json Describe(const Symbol& symbol)
    {
        json result{{"id", symbol.Id}, {"name", symbol.Name}, {"kind", symbol.Kind}, {"signature", symbol.Signature}};
        if (symbol.Node.child("location").attribute("file"))
        {
        const auto location = DeclarationLocation(symbol);
            result["path"] = RelativePath(location.Path);
            result["line"] = location.Line;
        }
        return result;
    }

    std::vector<Symbol> Matches(const json& args, const std::string& name)
    {
        SetActiveIndex(Project->Index());
        auto matches = FindSymbols(name);
        const auto path = args.value("path", "");
        if (!path.empty())
        {
            const auto requested = Project->Resolve(fs::u8path(path));
            matches.erase(std::remove_if(matches.begin(), matches.end(), [&](const auto& symbol) {
                return DeclarationLocation(symbol).Path != requested;
            }), matches.end());
        }
        return matches;
    }

    json Candidates(const std::vector<Symbol>& matches)
    {
        auto candidates = json::array();
        for (const auto& symbol : matches)
            candidates.push_back(Describe(symbol));
        return candidates;
    }

    json Read(const json& args)
    {
        const auto name = args.value("target", args.value("name", args.value("query", "")));
        if (name.empty())
            throw std::runtime_error("Provide a C++ symbol name or index ID.");
        const auto view = args.value("view", args.contains("query") ? "brief" : "overview");
        if (view == "references" || view == "uses")
        {
            const auto references = FindReferences(name);
            json items = json::array();
            for (const auto& reference : references)
                items.push_back({{"file", reference.File}, {"line", reference.Line},
                                 {"column", reference.Column}, {"symbol", reference.Symbol}});
            return {{"symbol", name}, {"used", !references.empty()}, {"references", std::move(items)}};
        }
        const auto matches = Matches(args, name);
        if (view == "brief" || view == "symbols")
            return {{"symbols", Candidates(matches)}};
        if (matches.empty())
            throw std::runtime_error("C++ symbol not found: " + name);
        if (matches.size() > 1)
            return {{"status", "ambiguous"}, {"candidates", Candidates(matches)}};
        const auto& symbol = matches.front();
        if (view == "definition" || view == "code")
            return {{"content", TextContent(CompactSource(ReadDefinition(symbol).Code))}};
        if (view == "overview" || view == "declaration")
            return {{"content", TextContent(CompactSource(ReadDeclaration(symbol)))}};
        auto result = Describe(symbol);
        if (view == "documentation")
            result["documentation"] = ReadDocumentation(symbol);
        else if (view == "members")
        {
            result["members"] = json::array();
            for (const auto& member : ReadTypeMembers(symbol))
                result["members"].push_back({{"name", member.Name}, {"kind", member.Kind}, {"access", member.Access}});
        }
        else
            throw std::runtime_error("Unsupported C++ read view.");
        return result;
    }

    json Edit(const json& args, bool deleting)
    {
        if (deleting)
        {
            const auto action = args.value("action", "preview");
            if (action == "apply")
            {
                if (args.size() != 2 || !Pending || Pending->Id != args.value("plan", ""))
                    throw std::runtime_error("Provide only the matching plan from this session.");
                if (Pending->Approval && (ApprovalDirectory.empty() ||
                    !fs::is_regular_file(ApprovalDirectory / (Pending->Id + ".approved"))))
                    throw std::runtime_error("Local approval is required for this deletion plan.");
                auto result = CommitEdits(Pending->Edits, Pending->Id);
                Pending.reset();
                return result;
            }
            if (action != "preview")
                throw std::runtime_error("Expected preview or apply.");
            Pending.reset();
            PendingSymbols.reset();
        }
        const bool parameterComments = deleting && args.contains("fields");
        const auto kind = args.value("kind", parameterComments ? "comment" : "code");
        if (deleting && kind != "comment" && args.value("reason", "").empty())
            throw std::runtime_error("Provide a reason for the deletion preview.");
        if (parameterComments && kind != "comment")
            throw std::runtime_error("Parameter annotations belong to the comment edit.");
        const auto id = Identifier();
        std::vector<SourceEdit> edits;
        std::vector<SourceEdit> withdraw;
        json review;
        if (!deleting && kind == "source_file")
        {
            if (args.size() != 3)
                throw std::runtime_error("Provide only kind, path and body to create C++ source.");
            const auto path = Project->Resolve(fs::u8path(args.at("path").get<std::string>()));
            auto body = args.at("body").get<std::string>();
            if (body.find_first_not_of(" \t\r\n") == std::string::npos)
                throw std::runtime_error("Provide the new C++ source content.");
            edits.push_back({path, {}, std::move(body), true});
        }
        else if (!deleting && kind == "include")
        {
            if (args.size() != 4)
                throw std::runtime_error("Provide only kind, path, old_code and body to replace an include.");
            const auto path = Project->Resolve(fs::u8path(args.at("path").get<std::string>()));
            Authorize(path);
            const auto before = args.at("old_code").get<std::string>();
            const auto after = args.at("body").get<std::string>();
            static const std::regex directive(R"include([ \t]*#[ \t]*include[ \t]+(?:"[^"\r\n]+"|<[^>\r\n]+>)[ \t]*)include");
            const auto lineBreak = after.find('\n');
            const bool appendsInclude = lineBreak == before.size() && after.compare(0, lineBreak, before) == 0
                && std::regex_match(after.substr(lineBreak + 1), directive);
            if (!std::regex_match(before, directive) || (!std::regex_match(after, directive) && !appendsInclude))
                throw std::runtime_error("Provide a replacement include or append one include to the existing directive.");
            edits.push_back(EditSource(path, before, after));
        }
        else if (!deleting && kind == "field_type")
        {
            if (args.size() != 4)
                throw std::runtime_error("Provide only kind, path, old_code and body to change a field type.");
            const auto path = Project->Resolve(fs::u8path(args.at("path").get<std::string>()));
            Authorize(path);
            const auto before = args.at("old_code").get<std::string>();
            const auto after = args.at("body").get<std::string>();
            static const std::regex field(R"([ \t]*[A-Za-z_][A-Za-z0-9_:]*[ \t]+([A-Za-z_][A-Za-z0-9_]*)[ \t]*;[ \t]*)");
            std::smatch oldMatch, newMatch;
            if (!std::regex_match(before, oldMatch, field) || !std::regex_match(after, newMatch, field)
                || oldMatch[1].str() != newMatch[1].str())
                throw std::runtime_error("Provide one field declaration with the same name before and after.");
            auto edit = EditSource(path, before, after);
            const auto offset = edit.Before.find(before);
            const auto end = offset + before.size();
            if ((offset != 0 && edit.Before[offset - 1] != '\n') ||
                (end < edit.Before.size() && edit.Before[end] != '\n' && edit.Before[end] != '\r'))
                throw std::runtime_error("The field declaration must match a complete source line.");
            edits.push_back(std::move(edit));
        }
        else if (deleting && kind == "code")
        {
            const auto path = Project->Resolve(fs::u8path(args.at("path").get<std::string>()));
            Authorize(path);
            edits.push_back(DeleteCodeFragment(path, args.at("old_code").get<std::string>()));
        }
        else
        {
            const auto name = args.value("target", args.value("name", ""));
            if (name.empty())
                throw std::runtime_error("Provide a C++ symbol name or index ID.");
            const auto matches = Matches(args, name);
            if (matches.empty())
                throw std::runtime_error("C++ symbol not found: " + name);
            if (matches.size() > 1)
                return {{"status", "ambiguous"}, {"candidates", Candidates(matches)}};
            const auto& symbol = matches.front();
            if (!deleting)
            {
                const auto payload = kind == "comment" ? "fields" : kind == "signature" ? "signature" :
                    kind == "member" ? "declaration" : kind == "rename" ? "new_name" : "body";
                for (const std::string field : {"fields", "signature", "declaration", "body", "new_name"})
                    if (args.contains(field) != (field == payload))
                        throw std::runtime_error("Provide only the edit payload for this Write kind.");
            }
            if (kind == "comment")
            {
                const auto part = args.value("part", "declaration");
                if (part != "declaration" && part != "definition")
                    throw std::runtime_error("Expected declaration or definition for documentation placement.");
                const auto location = part == "definition" ? ReadDefinition(symbol).Location
                    : DeclarationLocation(symbol);
                Authorize(location.Path);
                if (parameterComments)
                {
                    const auto& fields = args.at("fields");
                    if (fields.size() != 1 || !fields.contains("params"))
                        throw std::runtime_error("Provide the parameter annotation names in fields.params.");
                    const auto parameters = fields.at("params").get<std::vector<std::string>>();
                    if (parameters.empty())
                        throw std::runtime_error("Provide at least one parameter annotation name.");
                    for (const auto& name : parameters)
                        for (const auto parameter : symbol.Node.children("param"))
                            if (name == parameter.child_value("declname") || name == parameter.child_value("defname"))
                                throw std::runtime_error("Remove the parameter from the signature first: " + name);
                    edits.push_back(RemoveParameterComments(location, symbol, parameters));
                }
                else
            edits.push_back(deleting ? DeleteDocumentation(symbol) :
                        EditDocumentation(location, symbol, args.at("fields")));
            }
            else if (!deleting && kind == "code")
            edits.push_back(EditFunctionBody(symbol, args.at("body").get<std::string>()));
            else if (!deleting && kind == "member")
            edits.push_back(AddMember(symbol, args.at("declaration").get<std::string>()));
            else if (!deleting && (kind == "signature" || kind == "rename"))
            {
                const auto change = kind == "rename" ? json{{"name", args.at("new_name")}} : args.at("signature");
                auto signature = EditFunctionSignature(symbol, change);
                edits = std::move(signature.Edits);
                if (signature.AddsParameters && Published(symbol.Node))
                {
                    review = std::move(signature.Review);
                    if (!signature.WithdrawParameters.empty())
                    {
                        auto removal = RemoveParameterComments(DeclarationLocation(symbol), symbol,
                                                               signature.WithdrawParameters);
                        Authorize(removal.Path);
                        withdraw.push_back(std::move(removal));
                    }
                }
            }
            else
                throw std::runtime_error("Expected comment, code, signature, member, or rename.");
        }
        if (deleting && kind == "comment" && !args.contains("action"))
            return CommitEdits(edits, id);
        auto content = json::array();
        auto diff = json::array();
        bool changed = false;
        for (const auto& edit : edits)
        {
            Authorize(edit.Path);
            if (edit.Before == edit.After)
                continue;
            changed = true;
            for (auto& change : SourceChanges(edit))
            {
                auto blocks = json::object();
                if (!change.Removed.empty())
                {
                    blocks["removed"] = content.size();
                    content.push_back({{"type", "text"}, {"text", std::move(change.Removed)}});
                }
                if (!change.Added.empty())
                {
                    blocks["added"] = content.size();
                    content.push_back({{"type", "text"}, {"text", std::move(change.Added)}});
                }
                diff.push_back(std::move(blocks));
            }
        }
        if (!changed)
            return {{"status", "unchanged"}};
        json result;
        if (deleting)
        {
            const bool approval = kind != "comment";
            Pending = PendingEdit{id, approval, std::move(edits)};
            result = {{"status", "preview"}, {"plan", id}, {"approval_required", approval}};
        }
        else
        {
        if (!review.empty() && !ConfirmSignatureChange(Project->Scratch(), review.dump()))
            {
                result = CommitEdits(withdraw, id);
                result["status"] = "rejected";
                return result;
            }
            result = CommitEdits(edits, id);
        }
        result["content"] = std::move(content);
        result["diff"] = std::move(diff);
        return result;
    }

    json CommitEdits(const std::vector<SourceEdit>& edits, const std::string& plan)
    {
        auto files = json::array();
        for (const auto& edit : edits)
        {
            Authorize(edit.Path);
            if (edit.Create && fs::exists(fs::symlink_status(edit.Path)))
                throw std::runtime_error("The C++ source file already exists.");
            if (!edit.Create && ReadBytes(edit.Path) != edit.Before)
                throw std::runtime_error("The source changed before the edit could be written.");
            files.push_back(RelativePath(edit.Path));
        }
        std::size_t applied = 0;
        try
        {
            for (const auto& edit : edits)
            {
                ApplySourceEdit(edit, plan);
                ++applied;
            }
        }
        catch (...)
        {
            while (applied)
            {
                const auto& edit = edits[--applied];
                ApplySourceEdit({edit.Path, edit.After, edit.Before}, plan);
            }
            throw;
        }
        return {{"status", "applied"}, {"files", std::move(files)}};
    }

    json RemainingReferences(const SymbolDeletion& deletion)
    {
        auto references = json::array();
        for (const auto& reference : deletion.References)
            references.push_back({{"path", reference.File.generic_u8string()},
                                  {"line", reference.Line}, {"symbol", reference.Symbol}});
        return {{"status", "referenced"}, {"remaining_references", std::move(references)}};
    }

    json DeleteSymbols(const json& args)
    {
        const auto action = args.value("action", "");
        if (action == "apply")
        {
            if (!PendingSymbols || args.value("plan", "") != PendingSymbols->Id || args.size() != 2)
                throw std::runtime_error("Provide only the matching deletion plan from this session.");
            SetActiveIndex(Project->Index());
            std::vector<Symbol> current;
            for (const auto& previous : PendingSymbols->Symbols)
            {
                auto matches = FindSymbols(previous.Id);
                if (matches.size() != 1)
                    throw std::runtime_error("The indexed symbol changed. Preview the deletion again.");
                current.push_back(std::move(matches.front()));
            }
            const auto deletion = PreviewSymbolDeletion(current);
            if (!deletion.References.empty())
                return RemainingReferences(deletion);
            auto result = CommitEdits(PendingSymbols->Deletion.Edits, PendingSymbols->Id);
            PendingSymbols.reset();
            return result;
        }
        if (action != "" && action != "preview")
            throw std::runtime_error("Expected preview or apply.");
        Pending.reset();
        PendingSymbols.reset();
        const auto targets = args.value("targets", json::array({args}));
        if (targets.empty() || !targets.is_array())
            throw std::runtime_error("Provide at least one symbol.");
        std::vector<Symbol> symbols;
        SetActiveIndex(Project->Index());
        for (const auto& target : targets)
        {
            const auto name = target.value("target", target.value("name", ""));
            if (name.empty())
                throw std::runtime_error("Provide the name or ID of each symbol to delete.");
            const auto path = target.value("path", "");
            auto matches = FindSymbols(name);
            if (!path.empty())
            {
                const auto requested = Project->Resolve(fs::u8path(path));
                matches.erase(std::remove_if(matches.begin(), matches.end(), [&](const auto& symbol) {
                    return DeclarationLocation(symbol).Path != requested;
                }), matches.end());
            }
            if (matches.empty())
                throw std::runtime_error("C++ symbol not found: " + name);
            const auto sameDefinition = [](const Symbol& a, const Symbol& b) {
                const auto left = a.Node.child("location");
                const auto right = b.Node.child("location");
                const std::string_view file = left.attribute("bodyfile").value();
                const auto line = left.attribute("bodystart").as_uint();
                return a.Signature == b.Signature && !file.empty() && line &&
                    file == right.attribute("bodyfile").value() && line == right.attribute("bodystart").as_uint();
            };
            if (matches.size() > 1 && !std::all_of(matches.begin() + 1, matches.end(), [&](const auto& match) {
                    return sameDefinition(matches.front(), match);
                }))
                return {{"status", "ambiguous"}, {"candidates", Candidates(matches)}};
            auto related = FindSymbols(matches.front().Signature);
            for (auto& match : related)
                if ((match.Id == matches.front().Id || sameDefinition(match, matches.front())) &&
                    std::none_of(symbols.begin(), symbols.end(), [&](const auto& existing) { return existing.Id == match.Id; }))
                    symbols.push_back(std::move(match));
            if (std::none_of(symbols.begin(), symbols.end(), [&](const auto& existing) { return existing.Id == matches.front().Id; }))
                symbols.push_back(std::move(matches.front()));
        }
        auto deletion = PreviewSymbolDeletion(symbols);
        if (!deletion.References.empty())
            return RemainingReferences(deletion);
        PendingDeletion plan{Identifier(), std::move(symbols), std::move(deletion)};
        if (action.empty())
            return CommitEdits(plan.Deletion.Edits, plan.Id);
        PendingSymbols = std::move(plan);
        return {{"status", "preview"}, {"plan", PendingSymbols->Id}, {"remaining_references", json::array()}};
    }

    json Call(const std::string& name, const json& args)
    {
        if (name == "Read")
            return Read(args);
        if (name == "Delete" && (args.contains("targets") || args.value("kind", "") == "symbol" ||
            (args.value("action", "") == "apply" && PendingSymbols) ||
            ((args.contains("name") || args.contains("target")) && !args.contains("old_code") && !args.contains("fields") &&
                args.value("kind", "code") == "code")))
            return DeleteSymbols(args);
        if (name == "Write" || name == "Delete")
            return Edit(args, name == "Delete");
        const auto action = args.value("action", args.contains("project") ? "select_project" : "generate_website");
        if (action == "select_project")
        {
            const auto project = args.value("project", "");
            if (project.empty())
                throw std::runtime_error("Configure select_project requires a project root.");
            auto selected = std::make_unique<NativeProject>(fs::u8path(project), Project->DoxygenExecutable());
            if (selected->Root != Project->Root)
            {
                Project = std::move(selected);
                SetActiveProject(Project.get());
                SourceAuthorization = SourceWriteAuthorization{};
                Pending.reset();
                PendingSymbols.reset();
            }
            return {{"status", "selected"}, {"project", Project->Root.generic_u8string()}};
        }
        if (action == "status")
        {
            json status = {{"backend", "cpp"},
                           {"plan", Pending ? json(Pending->Id) : PendingSymbols ? json(PendingSymbols->Id) : json(nullptr)}};
            if (ProfilePath.empty())
                status["write_authorization"] = "checked_on_write";
            else
                status["mode"] = Profile.value("mode", "read_only");
            return status;
        }
        if (action == "abort")
        {
            Pending.reset();
            PendingSymbols.reset();
            return {{"status", "aborted"}};
        }
        if (action == "reindex")
        {
            Project->Index();
            return {{"status", "indexed"}};
        }
        if (action == "generate_website")
            return GenerateWebsite(args.value("audience", "developer"), args.value("publish", false));
        throw std::runtime_error("Unsupported native Configure action or audience.");
    }

    std::unique_ptr<NativeProject> Project;
    SourceWriteAuthorization SourceAuthorization;
    fs::path ProfilePath;
    std::string ProfileBytes;
    json Profile;
    fs::path ApprovalDirectory;
    std::string Version;
    std::optional<PendingEdit> Pending;
    std::optional<PendingDeletion> PendingSymbols;
};
}

int main(int argc, char** argv)
{
    try
    {
        std::map<std::string, fs::path> options;
        for (int i = 1; i < argc; i += 2)
        {
            const std::string option = argv[i];
            if (i + 1 == argc || (option != "--project" && option != "--doxygen" &&
                                 option != "--profile" && option != "--approval-dir"))
                throw std::runtime_error("Usage: WinyunqCodeSytle --doxygen PATH [--project PATH] [--profile PATH] [--approval-dir PATH]");
            options[option] = fs::u8path(argv[i + 1]);
        }
        const auto project = options.count("--project") ? options.at("--project") : fs::current_path();
        WinyunqCodeSytleServer server(project, options.at("--doxygen"), options["--profile"], options["--approval-dir"]);
        std::string line;
        while (std::getline(std::cin, line))
        {
            json response;
            try
            {
                response = server.Process(json::parse(line));
            }
            catch (const json::parse_error&)
            {
                response = WinyunqCodeSytleServer::Error(nullptr, -32700, "Invalid JSON.");
            }
            catch (const json::exception&)
            {
                response = WinyunqCodeSytleServer::Error(nullptr, -32602, "Invalid params.");
            }
            if (!response.is_null())
                std::cout << response.dump(-1, ' ', false, json::error_handler_t::replace) << std::endl;
        }
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
