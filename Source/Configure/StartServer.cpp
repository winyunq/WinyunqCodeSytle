#include "Internal/Core.h"
#include "Read/FindReferences.h"
#include "Configure/SelectProject.h"

#include <json.hpp>
#include <algorithm>
#include <iostream>
#include <map>
#include <memory>
#include <optional>
#include <random>
#include <stdexcept>

using nlohmann::json;
using namespace WinyunqCodeSytle;
using namespace WinyunqCodeSytle::Internal;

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
        properties.erase("old_code");
        properties["header"] = {{"type", "string"}, {"description", "Header name to #include into the active file (or path)."}};
        properties["fields"] = {{"type", "object"}, {"description", "Doxygen fields to add or update."}};
        properties["signature"] = {{"type", "object"}, {"description", "New name and/or parameter declarations."}};
        description = "Overwrite a semantic C++ target directly and return the applied diff. "
            "Payload infers kind automatically: fields (documentation), body (function body), signature (function signature), "
            "declaration (add member), new_name (rename), header (insert #include into active file). "
            "Use kind=source_file (path, body) to create a file.";
    }
    if (name == "Delete")
    {
        properties["fields"] = {{"type", "object"}, {"description", "Parameter annotations to remove."}};
        properties["targets"] = {{"type", "array"}, {"items", {{"type", "object"},
            {"properties", {{"name", {{"type", "string"}}}, {"path", {{"type", "string"}}},
                            {"target", properties.at("target")}}}, {"additionalProperties", false}}}};
    }
    if (name == "Configure")
    {
        properties["path"] = {{"type", "string"}, {"description", "Project-relative file path for select_file."}};
    }
    return {{"name", std::move(name)}, {"description", std::move(description)},
            {"inputSchema", {{"type", "object"}, {"properties", properties}, {"additionalProperties", false}}}};
}

const json Tools = json::array({
    Tool("Read", "Search for C++ symbols with query, or inspect a symbol/header with name (returns declaration and documentation by default; "
         "use view=definition for compact source, view=members for type members, view=references for usages).",
         {"name", "query", "target", "path", "view"}),
    Tool("Write", "Overwrite a semantic C++ target directly and return the applied diff. "
         "Payload infers kind automatically: fields (documentation), body (function body), signature (function signature), "
         "declaration (add member), new_name (rename). "
         "Use kind=source_file (path, body) to create a file, kind=include (path, old_code, body) to update #include, "
         "and kind=field_type (path, old_code, body) to change a field type.",
          {"kind", "name", "target", "path", "body", "declaration", "new_name", "part", "old_code"}),
    Tool("Delete", "Delete comments or island symbols directly. "
         "If target symbols still have external references, they are staged and remaining_references are returned; "
         "stage additional symbols to form an island, call action=commit (or push) once isolated, or action=reset to clear staged deletions.",
         {"action", "kind", "name", "target", "path", "old_code"}),
    Tool("Configure", "Use action=select_project and project=PATH to switch the active project, action=reindex to refresh the index, "
         "or action=generate_website (default; audience=developer|user, publish=true to commit and push to the documentation branch).",
         {"action", "project", "audience", "publish"})
});

std::string Identifier()
{
    std::random_device random;
    return std::to_string(random()) + "-" + std::to_string(random()) + "-" + std::to_string(random());
}

struct PendingDeletion
{
    std::string Id;
    std::vector<Symbol> Symbols;
    SymbolDeletion Deletion;
};

class WinyunqCodeSytleServer
{
public:
    WinyunqCodeSytleServer(fs::path root, fs::path doxygen)
        : Project(std::make_unique<NativeProject>(std::move(root), std::move(doxygen)))
    {
        SetActiveProject(Project.get());
    }

    ~WinyunqCodeSytleServer()
    {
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
            Version = "2025-11-25";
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
        if (matches.empty())
            if (auto file = FindFileSymbol(name))
                matches.push_back(std::move(*file));
        const auto kind = args.value("kind", "");
        const auto view = args.value("view", "");
        const bool typeDomain = args.contains("declaration") || kind == "member" || view == "members";
        const bool bodyDomain = (args.contains("body") && kind != "source_file") || view == "definition" || view == "code";
        const bool functionDomain = bodyDomain || args.contains("signature") || args.contains("new_name") || kind == "signature" || kind == "rename";
        if (typeDomain)
            matches.erase(std::remove_if(matches.begin(), matches.end(), [](const auto& symbol) {
                return symbol.Kind != "class" && symbol.Kind != "struct";
            }), matches.end());
        else if (functionDomain)
            matches.erase(std::remove_if(matches.begin(), matches.end(), [&](const auto& symbol) {
                if (symbol.Kind != "function")
                    return true;
                return bodyDomain && symbol.Node.child("location").attribute("bodystart").as_uint() == 0;
            }), matches.end());
        const auto path = args.value("path", "");
        if (!path.empty())
        {
            const auto requested = Project->Resolve(fs::u8path(path));
            ActiveFile = requested;
            matches.erase(std::remove_if(matches.begin(), matches.end(), [&](const auto& symbol) {
                return DeclarationLocation(symbol).Path != requested;
            }), matches.end());
        }
        else if (matches.size() > 1 && ActiveFile)
        {
            std::vector<Symbol> local;
            for (auto& symbol : matches)
                if (DeclarationLocation(symbol).Path == *ActiveFile)
                    local.push_back(symbol);
            if (!local.empty())
                matches = std::move(local);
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
            return {{"content", TextContent(WinyunqCodeSytle::FindReferences(name))}};
        const auto matches = Matches(args, name);
        if (view == "brief" || view == "symbols")
            return {{"symbols", Candidates(matches)}};
        if (matches.empty())
            throw std::runtime_error("C++ symbol not found: " + name);
        if (matches.size() > 1)
            return {{"status", "ambiguous"}, {"candidates", Candidates(matches)}};
        const auto& symbol = matches.front();
        if (view == "definition" || view == "code")
        {
            const auto def = ReadDefinition(symbol);
            ActiveFile = def.Location.Path;
            return {{"content", TextContent(CompactSource(def.Code))}};
        }
        ActiveFile = DeclarationLocation(symbol).Path;
        if (view == "declaration")
            return {{"content", TextContent(CompactSource(ReadDeclaration(symbol)))}};
        if (view == "overview")
        {
            auto result = Describe(symbol);
            result["documentation"] = ReadDocumentation(symbol);
            if (symbol.Kind != "file")
                result["declaration"] = CompactSource(ReadDeclaration(symbol));
            return result;
        }
        auto result = Describe(symbol);
        if (view == "documentation" || view == "comment")
            result["documentation"] = ReadDocumentation(symbol);
        else if (view == "members")
        {
            result["members"] = json::array();
            for (const auto& member : ReadTypeMembers(symbol))
                result["members"].push_back({{"name", member.Name}, {"kind", member.Kind}, {"access", member.Access}});
        }
        else
            throw std::runtime_error("Unsupported C++ read view: " + view +
                " (expected overview, declaration, definition, code, documentation, comment, members, references, uses, brief, or symbols).");
        return result;
    }

    json Edit(const json& args, bool deleting)
    {
        const bool parameterComments = deleting && args.contains("fields");
        const std::string inferredKind = args.contains("header") ? "include"
            : args.contains("fields") ? "comment"
            : args.contains("signature") ? "signature"
            : args.contains("declaration") ? "member"
            : args.contains("new_name") ? "rename"
            : "code";
        const auto kind = args.value("kind", inferredKind);
        const auto id = Identifier();
        const auto resolveTargetFile = [&]() -> fs::path {
            const auto explicitPath = args.value("path", "");
            if (!explicitPath.empty())
            {
                ActiveFile = Project->Resolve(fs::u8path(explicitPath));
                return *ActiveFile;
            }
            return *ActiveFile;
        };
        std::vector<SourceEdit> edits;
        std::vector<SourceEdit> withdraw;
        json review;
        if (!deleting && kind == "source_file")
        {
            const auto path = resolveTargetFile();
            auto body = args.at("body").get<std::string>();
            edits.push_back({path, {}, std::move(body), true});
        }
        else if (!deleting && kind == "include")
        {
            const auto path = resolveTargetFile();
            Authorize(path);
            auto header = args.at("header").get<std::string>();
            std::string directive;
            if (header.front() == '<' || header.front() == '"')
                directive = "#include " + header;
            else
            {
                if (fs::u8path(header).extension().empty())
                    header += ".h";
                std::string resolved = header;
                const auto sourceRoot = Project->Root / "Source";
                for (const auto& entry : fs::recursive_directory_iterator(sourceRoot))
                    if (entry.is_regular_file() && entry.path().filename().generic_u8string() == header)
                    {
                        resolved = entry.path().lexically_relative(sourceRoot).generic_u8string();
                        break;
                    }
                directive = "#include \"" + resolved + "\"";
            }
            const auto before = ReadBytes(path);
            std::vector<std::string> lines;
            std::size_t pos = 0;
            while (pos < before.size())
            {
                const auto nl = before.find('\n', pos);
                if (nl == std::string::npos)
                {
                    lines.push_back(before.substr(pos));
                    break;
                }
                lines.push_back(before.substr(pos, nl - pos + 1));
                pos = nl + 1;
            }
            const auto trimLine = [](std::string_view line) {
                while (!line.empty() && (line.front() == ' ' || line.front() == '\t')) line.remove_prefix(1);
                while (!line.empty() && (line.back() == '\r' || line.back() == '\n' || line.back() == ' ' || line.back() == '\t')) line.remove_suffix(1);
                return line;
            };
            if (std::none_of(lines.begin(), lines.end(), [&](const std::string& line) {
                return trimLine(line) == directive;
            }))
            {
                std::size_t insertAt = 0;
                for (std::size_t i = 0; i < lines.size(); ++i)
                {
                    const auto trimmed = trimLine(lines[i]);
                    if (trimmed.rfind("#include", 0) == 0 || trimmed == "#pragma once")
                        insertAt = i + 1;
                }
                lines.insert(lines.begin() + static_cast<std::ptrdiff_t>(insertAt), directive + "\n");
            }
            std::string after;
            for (const auto& line : lines)
                after += line;
            edits.push_back({path, before, std::move(after)});
        }
        else if (deleting && kind == "code")
        {
            const auto path = resolveTargetFile();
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
                throw std::runtime_error("Expected comment, code, signature, member, rename, or include.");
        }
        if (!edits.empty())
            ActiveFile = edits.front().Path;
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
        json result = CommitEdits(edits, id);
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

    json StagedResponse(const std::vector<Symbol>& symbols, const SymbolDeletion& deletion)
    {
        auto staged = json::array();
        for (const auto& symbol : symbols)
            staged.push_back(symbol.Name);
        auto response = RemainingReferences(deletion);
        response["status"] = "staged";
        response["staged"] = std::move(staged);
        return response;
    }

    json DeleteSymbols(const json& args)
    {
        const auto action = args.value("action", "");
        if (action == "reset")
        {
            PendingSymbols.reset();
            return {{"status", "reset"}};
        }
        SetActiveIndex(Project->Index());
        std::vector<Symbol> symbols;
        if (PendingSymbols)
        {
            for (const auto& previous : PendingSymbols->Symbols)
            {
                auto matches = FindSymbols(previous.Id);
                if (!matches.empty())
                    symbols.push_back(std::move(matches.front()));
            }
        }
        if (action == "commit" || action == "push" || action == "apply")
        {
            if (symbols.empty())
                return {{"status", "unchanged"}};
            auto deletion = PreviewSymbolDeletion(symbols);
            if (!deletion.References.empty())
            {
                PendingSymbols = PendingDeletion{Identifier(), symbols, deletion};
                return StagedResponse(symbols, deletion);
            }
            auto result = CommitEdits(deletion.Edits, Identifier());
            PendingSymbols.reset();
            return result;
        }
        const auto targets = args.value("targets", json::array({args}));
        for (const auto& target : targets)
        {
            const auto name = target.value("target", target.value("name", ""));
            if (name.empty())
                continue;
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
        {
            PendingSymbols = PendingDeletion{Identifier(), symbols, deletion};
            return StagedResponse(symbols, deletion);
        }
        auto result = CommitEdits(deletion.Edits, Identifier());
        PendingSymbols.reset();
        return result;
    }

    json Call(const std::string& name, const json& args)
    {
        if (name == "Read")
            return Read(args);
        const auto deleteAction = args.value("action", "");
        if (name == "Delete" && (args.contains("targets") || args.value("kind", "") == "symbol" ||
            deleteAction == "commit" || deleteAction == "push" || deleteAction == "reset" || deleteAction == "apply" ||
            ((args.contains("name") || args.contains("target")) && !args.contains("old_code") && !args.contains("fields") &&
                args.value("kind", "code") == "code")))
            return DeleteSymbols(args);
        if (name == "Write" || name == "Delete")
            return Edit(args, name == "Delete");
        const auto action = args.value("action", args.contains("project") ? "select_project" : args.contains("path") ? "select_file" : "generate_website");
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
                PendingSymbols.reset();
                ActiveFile.reset();
            }
            return {{"status", "selected"}, {"project", Project->Root.generic_u8string()}};
        }
        if (action == "select_file")
        {
            ActiveFile = Project->Resolve(fs::u8path(args.at("path").get<std::string>()));
            return {{"status", "selected"}, {"file", RelativePath(*ActiveFile)}};
        }
        if (action == "status")
            return {{"backend", "cpp"}, {"staged_deletions", PendingSymbols ? PendingSymbols->Symbols.size() : 0},
                    {"active_file", ActiveFile ? RelativePath(*ActiveFile) : ""}};
        if (action == "reindex")
        {
            Project->Index();
            return {{"status", "indexed"}};
        }
        if (action == "generate_website")
            return GenerateWebsiteJson(args.value("audience", "developer"), args.value("publish", false));
        throw std::runtime_error("Unsupported native Configure action or audience.");
    }

    std::unique_ptr<NativeProject> Project;
    std::string Version;
    std::optional<PendingDeletion> PendingSymbols;
    std::optional<fs::path> ActiveFile;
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
            if (i + 1 == argc || (option != "--project" && option != "--doxygen"))
                throw std::runtime_error("Usage: WinyunqCodeSytle [--project PATH] [--doxygen PATH]");
            options[option] = fs::u8path(argv[i + 1]);
        }
        const auto project = options.count("--project") ? options.at("--project") : fs::current_path();
        WinyunqCodeSytleServer server(project, options["--doxygen"]);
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
