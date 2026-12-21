#include "EditDocumentation.h"
#include "Read/ReadDocumentation.h"

#include <algorithm>
#include <optional>
#include <regex>
#include <sstream>
#include <stdexcept>

namespace WinyunqCodeSytle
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
    std::string Command;   // e.g. "brief", "param", "return", "note", "par", "code", or "" for untagged leading text
    std::string Direction; // e.g. "in", "out", "in,out"
    std::string Key;       // e.g. parameter name or @par title
    std::string Body;      // rendered raw text of this entry (without comment prefix)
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
            if (rest.size() >= 2 && rest.compare(rest.size() - 2, 2, "*/") == 0)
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
    static const std::regex keyRest(R"(^(\S+)(?:[ \t]+(.*))?$)");
    std::vector<DocEntry> entries;
    bool inFence = false;
    for (const auto& line : lines)
    {
        if (inFence)
        {
            entries.back().Body += "\n" + line;
            if (line.find("@endcode") != std::string::npos || line.find("\\endcode") != std::string::npos ||
                line.find("@endverbatim") != std::string::npos || line.find("\\endverbatim") != std::string::npos)
                inFence = false;
            continue;
        }
        std::smatch match;
        if (std::regex_match(line, match, cmdLine))
        {
            DocEntry entry;
            entry.Command = match[1].str();
            entry.Direction = match[2].str();
            const auto rest = match[4].str();
            if (entry.Command == "param" || entry.Command == "tparam" || entry.Command == "retval")
            {
                std::smatch km;
                if (std::regex_match(rest, km, keyRest))
                    entry.Key = km[1].str();
            }
            else if (entry.Command == "par")
            {
                entry.Key = Trim(rest);
            }
            entry.Body = line;
            entries.push_back(std::move(entry));
            if (entries.back().Command == "code" || entries.back().Command == "verbatim")
                inFence = true;
            continue;
        }
        if (entries.empty())
            entries.push_back({"", "", "", line});
        else
            entries.back().Body += "\n" + line;
    }
    return entries;
}

std::string NormalizeCommand(const std::string& field, bool isObject)
{
    if (isObject && field == "params")
        return "param";
    if (isObject && field == "tparams")
        return "tparam";
    return field;
}

std::string FormatTagLine(const std::string& command, const std::string& direction,
                          const std::string& key, const std::string& value)
{
    if (command == "code")
    {
        if (value.rfind("@code", 0) == 0 || value.rfind("\\code", 0) == 0)
            return value;
        return "@code{.cpp}\n" + value + "\n@endcode";
    }
    if (command == "par")
        return "@par " + key + "\n" + value;

    std::string out = "@" + command;
    if (!direction.empty())
        out += "[" + direction + "]";
    if (!key.empty())
        out += " " + key;
    out += " " + value;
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
           indentation + " */" + newline;
}
}

SourceEdit EditDocumentation(const Symbol& symbol, std::string_view comment)
{
    return EditDocumentation(DeclarationLocation(symbol), comment);
}

/// @brief 在指定的声明或定义上预览 Doxygen 注释的新增或更新。
/// @details 输入是注释正文。函数在源码中生成行注释前缀并保留缩进和换行，将已有的连续文档行作为一个整体更新。Doxygen 在索引或导出时解析正文中的命令。
/// @param[in] location 由源码索引确定的目标文件和签名起始行。
/// @param[in] comment 注释正文。空正文用于删除现有的连续文档行。
/// @return 包含目标文件、修改前内容和修改后内容的预览。
SourceEdit EditDocumentation(const SourceLocation& location, std::string_view comment)
{
    auto before = ReadBytes(location.Path);
    const auto declaration = DeclarationOffset(before, location);
    const auto indentation = before.substr(declaration, before.find_first_not_of(" \t", declaration) - declaration);
    const auto [start, documentationEnd] = DocumentationRange(before, declaration);
    const char* newline = before.find("\r\n") != std::string::npos ? "\r\n" : "\n";
    auto after = before;
    after.replace(start, documentationEnd - start, FormatDocumentation(comment, indentation + "///", newline));
    return {location.Path, std::move(before), std::move(after)};
}

SourceEdit EditDocumentation(const SourceLocation& location, const Symbol&, const nlohmann::json& fields)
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
    const bool block = opening != std::string_view::npos && raw.substr(opening, 2) == "/*";
    const char* newline = before.find("\r\n") == std::string::npos ? "\n" : "\r\n";

    auto entries = ParseEntries(ExtractLogicalLines(raw, block));

    for (const auto& [rawField, value] : fields.items())
    {
        if (!std::regex_match(rawField, validCommand))
            throw std::runtime_error("Invalid Doxygen command name: " + rawField);
        const auto command = NormalizeCommand(rawField, value.is_object());

        if (value.is_string())
        {
            const auto text = ValidateText(value.get<std::string>(), block);
            DocEntry updated{command, "", "", FormatTagLine(command, "", "", text)};
            auto it = std::find_if(entries.begin(), entries.end(), [&](const DocEntry& e) {
                return e.Command == command || (command == "brief" && e.Command.empty());
            });
            if (it != entries.end())
                *it = std::move(updated);
            else if (command == "brief")
                entries.insert(entries.begin(), std::move(updated));
            else
                entries.push_back(std::move(updated));
        }
        else if (value.is_array())
        {
            if (value.empty())
                throw std::runtime_error("Provide a non-empty list for documentation field: " + rawField);
            std::vector<DocEntry> replacements;
            for (const auto& item : value)
            {
                if (!item.is_string())
                    throw std::runtime_error("Documentation field array entries must be strings: " + rawField);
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
                throw std::runtime_error("Provide a non-empty object for documentation field: " + rawField);
            for (const auto& [key, desc] : value.items())
            {
                if (!desc.is_string())
                    throw std::runtime_error("Documentation field entries must be strings: " + rawField + "." + key);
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
            throw std::runtime_error("Documentation field value must be a string, array, or object: " + rawField);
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
