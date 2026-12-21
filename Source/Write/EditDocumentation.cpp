#include "EditDocumentation.h"
#include "Internal/Core.h"

#include <algorithm>
#include <regex>
#include <sstream>
#include <stdexcept>

namespace WinyunqCodeSytle::Internal
{
std::pair<std::size_t, std::size_t> DocumentationRange(const std::string& before, std::size_t declaration)
{
    const auto firstToken = before.find_first_not_of(" \t", declaration);
    if (firstToken == std::string::npos)
        return {declaration, declaration};
    const auto indentation = before.substr(declaration, firstToken - declaration);
    auto documentationEnd = declaration;
    static const std::regex reflection(
        R"((?:^|\n)([ \t]*U(?:CLASS|STRUCT|ENUM|INTERFACE|FUNCTION|PROPERTY|DELEGATE)\([^;{}]*\)[ \t\r]*\n)$)");
    std::match_results<std::string::const_iterator> macro;
    if (std::regex_search(before.cbegin(), before.cbegin() + declaration, macro, reflection))
        documentationEnd = static_cast<std::size_t>(macro.position(1));

    auto start = documentationEnd;
    while (start)
    {
        auto previous = start > 1 ? before.rfind('\n', start - 2) : std::string::npos;
        previous = previous == std::string::npos ? 0 : previous + 1;
        if (before.compare(previous, indentation.size() + 3, indentation + "///") != 0)
            break;
        start = previous;
    }
    if (start == documentationEnd && start != 0)
    {
        const auto last = before.find_last_not_of(" \t\r\n", start - 1);
        if (last != std::string::npos && last >= 2 && before.compare(last - 2, 3, "**/") == 0)
        {
            const auto opening = before.rfind("/*", last - 2);
            if (opening != std::string::npos &&
                (before.compare(opening, 3, "/**") == 0 || before.compare(opening, 3, "/*!") == 0) &&
                before.find("*/", opening + 2) == last - 1)
            {
                const auto line = opening ? before.rfind('\n', opening - 1) : std::string::npos;
                const auto beginning = line == std::string::npos ? 0 : line + 1;
                auto first = before.find_first_not_of(" \t", beginning);
                if (beginning == 0 && before.compare(0, 3, "\xEF\xBB\xBF") == 0)
                    first = before.find_first_not_of(" \t", 3);
                if (first == opening)
                    start = opening > 0 && beginning == 0 && first >= 3 &&
                            before.compare(0, 3, "\xEF\xBB\xBF") == 0 ? 3 : beginning;
            }
        }
    }
    return {start, documentationEnd};
}

namespace
{
std::size_t DeclarationOffset(const std::string& source, const SourceLocation& location)
{
    std::size_t declaration = 0;
    for (unsigned line = 1; line < location.Line; ++line)
    {
        declaration = source.find('\n', declaration);
        if (declaration == std::string::npos)
            throw std::runtime_error("Declaration line is outside the source file.");
        ++declaration;
    }
    const auto firstToken = source.find_first_not_of(" \t", declaration);
    if (firstToken == std::string::npos || source[firstToken] == '\n' ||
        source[firstToken] == '\r' || source[firstToken] == '{')
        throw std::runtime_error("Expected a declaration or definition signature at the indexed line.");
    return declaration;
}

std::string FormatDocumentation(std::string_view comment, const std::string& prefix, const char* newline)
{
    std::string formatted;
    while (!comment.empty())
    {
        const auto end = comment.find('\n');
        auto line = comment.substr(0, end);
        if (!line.empty() && line.back() == '\r')
            line.remove_suffix(1);
        if (line.find('\r') != std::string_view::npos || (!line.empty() && line.back() == '\\'))
            throw std::runtime_error("Documentation cannot contain a line continuation.");
        formatted += prefix;
        if (!line.empty())
        {
            formatted += ' ';
            formatted += line;
        }
        formatted += newline;
        if (end == std::string_view::npos)
            break;
        comment.remove_prefix(end + 1);
    }
    return formatted;
}

std::string Trim(std::string_view text)
{
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == std::string_view::npos)
        return {};
    const auto last = text.find_last_not_of(" \t\r\n");
    return std::string(text.substr(first, last - first + 1));
}

std::string ValidateText(const std::string& input, bool block)
{
    if (input.find('\0') != std::string::npos)
        throw std::runtime_error("Provide a non-empty documentation field.");
    auto value = Trim(input);
    if (value.empty())
        throw std::runtime_error("Provide a non-empty documentation field.");
    if (block && value.find("*/") != std::string::npos)
        throw std::runtime_error("Documentation cannot contain a comment terminator.");
    return value;
}

struct DocEntry
{
    std::string Command;
    std::string Direction;
    std::string Key;
    std::string Body;
};

std::vector<std::string> ExtractLogicalLines(const std::string& raw, bool block)
{
    std::vector<std::string> lines;
    std::istringstream stream(raw);
    for (std::string line; std::getline(stream, line); )
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        const auto pos = line.find_first_not_of(" \t");
        if (pos == std::string::npos)
        {
            lines.emplace_back();
            continue;
        }
        auto rest = line.substr(pos);
        if (!block)
        {
            if (rest.rfind("///", 0) == 0)
            {
                rest.erase(0, 3);
                if (!rest.empty() && rest.front() == ' ')
                    rest.erase(0, 1);
            }
        }
        else
        {
            if (rest.rfind("/**", 0) == 0 || rest.rfind("/*!", 0) == 0)
                rest.erase(0, 3);
            if (rest.size() >= 3 && rest.compare(rest.size() - 3, 3, "**/") == 0)
                rest.erase(rest.size() - 3);
            else if (rest.size() >= 2 && rest.compare(rest.size() - 2, 2, "*/") == 0)
                rest.erase(rest.size() - 2);
            const auto star = rest.find_first_not_of(" \t");
            if (star != std::string::npos && rest[star] == '*')
            {
                rest.erase(0, star + 1);
                if (!rest.empty() && rest.front() == ' ')
                    rest.erase(0, 1);
            }
            if (lines.empty() && Trim(rest).empty())
                continue;
        }
        lines.push_back(std::move(rest));
    }
    while (!lines.empty() && Trim(lines.back()).empty())
        lines.pop_back();
    return lines;
}

std::vector<DocEntry> ParseEntries(const std::vector<std::string>& lines)
{
    static const std::regex cmdLine(R"(^[@\\]([A-Za-z][A-Za-z0-9_]*)(?:\[([^\]]+)\])?(?:\{([^}]*)\})?(?:[ \t]+(.*))?$)");
    static const std::regex firstToken(R"(^(\S+))");
    std::vector<DocEntry> entries;
    for (const auto& line : lines)
    {
        std::smatch match;
        if (std::regex_match(line, match, cmdLine))
        {
            DocEntry entry;
            entry.Command = match[1].str();
            entry.Direction = match[2].str();
            const auto rest = Trim(match[4].str());
            std::smatch km;
            if (std::regex_search(rest, km, firstToken))
                entry.Key = km[1].str();
            entry.Body = line;
            entries.push_back(std::move(entry));
            continue;
        }
        if (entries.empty())
            entries.push_back({"", "", "", line});
        else
            entries.back().Body += "\n" + line;
    }
    return entries;
}

std::string FormatTagLine(const std::string& command, const std::string& direction,
                          const std::string& key, const std::string& value)
{
    std::string out = "@" + command;
    if (!direction.empty())
        out += "[" + direction + "]";
    if (!key.empty())
        out += " " + key;
    if (!value.empty())
        out += (value.front() == '\n' ? "" : " ") + value;
    return out;
}

std::string RenderEntries(const std::vector<DocEntry>& entries, const std::string& indentation,
                          bool block, const char* newline)
{
    if (entries.empty())
        return {};
    std::string combined;
    for (std::size_t i = 0; i < entries.size(); ++i)
    {
        if (i > 0)
            combined += '\n';
        combined += entries[i].Body;
    }
    if (!block)
        return FormatDocumentation(combined, indentation + "///", newline);
    return indentation + "/**" + newline + FormatDocumentation(combined, indentation + " *", newline) +
           indentation + " **/" + newline;
}
}

SourceEdit EditDocumentation(const Symbol& symbol, std::string_view comment)
{
    return EditDocumentation(DeclarationLocation(symbol), comment);
}

SourceEdit EditDocumentation(const SourceLocation& location, std::string_view comment)
{
    auto before = ReadBytes(location.Path);
    const auto declaration = DeclarationOffset(before, location);
    const auto indentation = before.substr(declaration, before.find_first_not_of(" \t", declaration) - declaration);
    const auto [start, documentationEnd] = DocumentationRange(before, declaration);
    const char* newline = before.find("\r\n") != std::string::npos ? "\r\n" : "\n";
    auto after = before;
    const auto replacement = comment.empty()
        ? std::string{}
        : indentation + "/**" + newline + FormatDocumentation(comment, indentation + " *", newline) +
          indentation + " **/" + newline;
    after.replace(start, documentationEnd - start, replacement);
    return {location.Path, std::move(before), std::move(after)};
}

SourceEdit EditDocumentation(const SourceLocation& location, const Symbol& symbol, const nlohmann::json& fields)
{
    if (!fields.is_object() || fields.empty())
        throw std::runtime_error("Provide a non-empty object of documentation fields.");

    static const std::regex validCommand("[A-Za-z][A-Za-z0-9_]*");
    auto before = ReadBytes(location.Path);
    const auto declaration = DeclarationOffset(before, location);
    const auto indentation = before.substr(declaration, before.find_first_not_of(" \t", declaration) - declaration);
    const auto [start, end] = DocumentationRange(before, declaration);
    const auto raw = before.substr(start, end - start);
    const auto opening = raw.find_first_not_of(" \t");
    const bool block = opening == std::string_view::npos || raw.substr(opening, 2) == "/*";
    const char* newline = before.find("\r\n") == std::string::npos ? "\n" : "\r\n";

    auto entries = ParseEntries(ExtractLogicalLines(raw, block));
    if (symbol.Kind == "file" &&
        std::none_of(entries.begin(), entries.end(), [](const DocEntry& e) { return e.Command == "file"; }))
        entries.insert(entries.begin(), {"file", "", "", "@file"});

    for (const auto& [command, value] : fields.items())
    {
        if (!std::regex_match(command, validCommand))
            throw std::runtime_error("Invalid Doxygen command name: " + command);

        if (value.is_string())
        {
            const auto text = ValidateText(value.get<std::string>(), block);
            DocEntry updated{command, "", "", FormatTagLine(command, "", "", text)};
            auto it = std::find_if(entries.begin(), entries.end(), [&](const DocEntry& e) {
                return e.Command == command;
            });
            if (it != entries.end())
                *it = std::move(updated);
            else
                entries.push_back(std::move(updated));
        }
        else if (value.is_array())
        {
            if (value.empty())
                throw std::runtime_error("Provide a non-empty list for documentation field: " + command);
            std::vector<DocEntry> replacements;
            for (const auto& item : value)
            {
                if (!item.is_string())
                    throw std::runtime_error("Documentation field array entries must be strings: " + command);
                const auto text = ValidateText(item.get<std::string>(), block);
                replacements.push_back({command, "", "", FormatTagLine(command, "", "", text)});
            }
            auto first = std::find_if(entries.begin(), entries.end(), [&](const DocEntry& e) {
                return e.Command == command;
            });
            if (first != entries.end())
            {
                const auto insertAt = static_cast<std::size_t>(first - entries.begin());
                entries.erase(std::remove_if(entries.begin(), entries.end(), [&](const DocEntry& e) {
                    return e.Command == command;
                }), entries.end());
                entries.insert(entries.begin() + static_cast<std::ptrdiff_t>(insertAt),
                               replacements.begin(), replacements.end());
            }
            else
            {
                entries.insert(entries.end(), replacements.begin(), replacements.end());
            }
        }
        else if (value.is_object())
        {
            if (value.empty())
                throw std::runtime_error("Provide a non-empty object for documentation field: " + command);
            for (const auto& [key, desc] : value.items())
            {
                if (!desc.is_string())
                    throw std::runtime_error("Documentation field entries must be strings: " + command + "." + key);
                const auto text = ValidateText(desc.get<std::string>(), block);
                auto it = std::find_if(entries.begin(), entries.end(), [&](const DocEntry& e) {
                    return e.Command == command && e.Key == key;
                });
                const auto direction = it != entries.end() ? it->Direction : "";
                DocEntry updated{command, direction, key, FormatTagLine(command, direction, key, text)};
                if (it != entries.end())
                    *it = std::move(updated);
                else
                    entries.push_back(std::move(updated));
            }
        }
        else
        {
            throw std::runtime_error("Documentation field value must be a string, array, or object: " + command);
        }
    }

    auto after = before;
    after.replace(start, end - start, RenderEntries(entries, indentation, block, newline));
    return {location.Path, std::move(before), std::move(after)};
}

SourceEdit RemoveParameterComments(const SourceLocation& location, const Symbol&,
                                     const std::vector<std::string>& names)
{
    auto before = ReadBytes(location.Path);
    const auto declaration = DeclarationOffset(before, location);
    const auto indentation = before.substr(declaration, before.find_first_not_of(" \t", declaration) - declaration);
    const auto [start, end] = DocumentationRange(before, declaration);
    const auto raw = before.substr(start, end - start);
    const auto opening = raw.find_first_not_of(" \t");
    const bool block = opening != std::string_view::npos && raw.substr(opening, 2) == "/*";
    const char* newline = before.find("\r\n") == std::string::npos ? "\n" : "\r\n";

    auto entries = ParseEntries(ExtractLogicalLines(raw, block));
    entries.erase(std::remove_if(entries.begin(), entries.end(), [&](const DocEntry& e) {
        return e.Command == "param" && std::find(names.begin(), names.end(), e.Key) != names.end();
    }), entries.end());

    auto after = before;
    after.replace(start, end - start, RenderEntries(entries, indentation, block, newline));
    return {location.Path, std::move(before), std::move(after)};
}
}

namespace WinyunqCodeSytle
{
std::string EditDocumentation(std::string_view symbol, std::string_view fieldsJson)
{
    SetActiveIndex(ActiveProject().Index());
    const auto sym = Internal::SelectDocumentTarget(symbol);
    const auto loc = Internal::DeclarationLocation(sym);
    const auto fields = nlohmann::json::parse(fieldsJson);
    const auto edit = Internal::EditDocumentation(loc, sym, fields);
    return Internal::ApplyAndFormatEdits({edit}).dump();
}
}
