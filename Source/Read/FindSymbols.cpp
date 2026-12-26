#include "FindSymbols.h"
#include "Internal/Core.h"

#include <stdexcept>
#include <unordered_set>

namespace WinyunqCodeSytle::Internal
{
namespace
{
std::string Text(pugi::xml_node node)
{
    std::string text;
    for (auto child : node.children())
        text += child.type() == pugi::node_pcdata ? child.value() : Text(child);
    return text;
}

std::shared_ptr<pugi::xml_document> Load(const fs::path& path)
{
    auto document = std::make_shared<pugi::xml_document>();
    const auto bytes = ReadBytes(path);
    const auto parsed = document->load_buffer(bytes.data(), bytes.size(), pugi::parse_default | pugi::parse_ws_pcdata);
    if (!parsed)
        throw std::runtime_error("Cannot read Doxygen XML: " + std::string(parsed.description()));
    return document;
}

std::string ShortName(std::string_view name)
{
    const auto scope = name.rfind("::");
    return std::string(scope == std::string_view::npos ? name : name.substr(scope + 2));
}
}

std::vector<Symbol> FindSymbols(std::string_view name, SymbolDomain domain)
{
    const auto& index = ActiveIndex();
    const auto listing = Load(index / "index.xml");
    const auto shortName = ShortName(name.substr(0, name.find('(')));
    const bool scanCompounds = domain == SymbolDomain::Any || domain == SymbolDomain::Type;
    const bool scanMembers = domain != SymbolDomain::Type;
    const bool functionsOnly = domain == SymbolDomain::Function || domain == SymbolDomain::Definition;
    const auto matchesQualified = [](std::string_view full, std::string_view query) {
        if (full == query)
            return true;
        return full.size() > query.size() + 2 &&
            full.compare(full.size() - query.size(), query.size(), query) == 0 &&
            full.compare(full.size() - query.size() - 2, 2, "::") == 0;
    };
    const auto paramCount = [](pugi::xml_node node) {
        std::size_t count = 0;
        for (auto p : node.children("param"))
            (void)p, ++count;
        return count;
    };
    std::vector<Symbol> results;
    std::unordered_set<std::string> ids;
    for (auto compound : listing->child("doxygenindex").children("compound"))
    {
        const std::string ref = compound.attribute("refid").value();
        const std::string compoundName = compound.child_value("name");
        const auto kind = std::string_view(compound.attribute("kind").value());
        const bool allowedCompound = domain == SymbolDomain::Type
            ? (kind == "class" || kind == "struct")
            : (kind != "file" && kind != "dir");
        const bool matchCompound = scanCompounds && allowedCompound &&
            (name == ref || ShortName(compoundName) == shortName);
        bool matchMember = false;
        if (scanMembers)
        {
            for (auto member : compound.children("member"))
            {
                if (functionsOnly && std::string_view(member.attribute("kind").value()) != "function")
                    continue;
                if (shortName == member.child_value("name") || name == member.attribute("refid").value())
                {
                    matchMember = true;
                    break;
                }
            }
        }
        if (!matchCompound && !matchMember)
            continue;
        const auto document = Load(index / (ref + ".xml"));
        const auto definition = document->child("doxygen").child("compounddef");
        if (matchCompound && (name == ref || matchesQualified(compoundName, name) || name == shortName) && ids.insert(ref).second)
            results.push_back({ref, compoundName, std::string(kind), compoundName, document, definition});
        if (!matchMember)
            continue;
        for (auto section : definition.children("sectiondef"))
            for (auto node : section.children("memberdef"))
            {
                const std::string_view memberKind = node.attribute("kind").value();
                if (functionsOnly && memberKind != "function")
                    continue;
                if (domain == SymbolDomain::Definition && node.child("location").attribute("bodystart").as_uint() == 0)
                    continue;
                const std::string id = node.attribute("id").value();
                const std::string local = node.child_value("name");
                if (shortName != local && name != id)
                    continue;
                std::string qualified = node.child_value("qualifiedname");
                if (qualified.empty())
                    qualified = (kind == "file" ? "" : compoundName + "::") + local;
                const auto signature = qualified + Text(node.child("argsstring"));
                if ((name == id || name == local || matchesQualified(qualified, name) || matchesQualified(signature, name)) && ids.insert(id).second)
                {
                    const bool hasBody = node.child("location").attribute("bodystart").as_uint() != 0;
                    const auto count = paramCount(node);
                    bool merged = false;
                    if (memberKind == "function")
                    {
                        for (auto& existing : results)
                        {
                            if (existing.Kind == "function" && existing.Name == qualified && paramCount(existing.Node) == count)
                            {
                                const bool existingHasBody = existing.Node.child("location").attribute("bodystart").as_uint() != 0;
                                if (hasBody && !existingHasBody)
                                    existing = {id, qualified, std::string(memberKind), signature, document, node};
                                merged = true;
                                break;
                            }
                        }
                    }
                    if (!merged)
                        results.push_back({id, qualified, std::string(memberKind), signature, document, node});
                }
            }
    }
    return results;
}

Symbol SelectSymbol(std::string_view name)
{
    return FindSymbols(name).front();
}

std::optional<Symbol> FindFileSymbol(std::string_view target)
{
    if (target.empty())
        return std::nullopt;
    const auto& project = ActiveProject();
    const auto& index = ActiveIndex();
    const auto listing = Load(index / "index.xml");
    std::string normalized(target);
    for (auto& ch : normalized)
        if (ch == '\\')
            ch = '/';
    std::vector<Symbol> matches;
    for (auto compound : listing->child("doxygenindex").children("compound"))
    {
        if (std::string_view(compound.attribute("kind").value()) != "file")
            continue;
        const std::string ref = compound.attribute("refid").value();
        const std::string fileName = compound.child_value("name");
        const auto document = Load(index / (ref + ".xml"));
        const auto definition = document->child("doxygen").child("compounddef");
        const auto rawPath = definition.child("location").attribute("file").value();
        if (!rawPath || !*rawPath)
            continue;
        const auto resolved = project.Resolve(fs::u8path(rawPath));
        const auto relative = resolved.lexically_relative(project.Root).generic_u8string();
        if (normalized == ref || normalized == fileName || normalized == relative ||
            resolved == fs::weakly_canonical(project.Root / fs::u8path(normalized)))
            matches.push_back({ref, relative, "file", relative, document, definition});
    }
    if (matches.empty())
        return std::nullopt;
    if (matches.size() > 1)
        throw std::runtime_error("Ambiguous file target; specify the project-relative path: " + std::string(target));
    return std::move(matches.front());
}

Symbol SelectDocumentTarget(std::string_view target)
{
    if (auto file = FindFileSymbol(target))
        return std::move(*file);
    return SelectSymbol(target);
}
}

namespace WinyunqCodeSytle
{
std::string FindSymbols(std::string_view query)
{
    SetActiveIndex(ActiveProject().Index());
    nlohmann::json list = nlohmann::json::array();
    for (const auto& sym : Internal::FindSymbols(query))
    {
        const auto loc = Internal::DeclarationLocation(sym);
        list.push_back({{"id", sym.Id}, {"name", sym.Name}, {"kind", sym.Kind},
                        {"signature", sym.Signature},
                        {"path", loc.Path.lexically_relative(ActiveProject().Root).generic_u8string()},
                        {"line", loc.Line}});
    }
    return nlohmann::json{{"symbols", std::move(list)}}.dump();
}
}
