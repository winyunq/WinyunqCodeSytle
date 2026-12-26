#include "EditSource.h"
#include "Internal/Core.h"

#include <algorithm>
#include <cstdlib>
#include <cctype>
#include <cstddef>
#include <fstream>
#include <stdexcept>
#include <system_error>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace WinyunqCodeSytle::Internal
{
namespace
{
using Index = std::ptrdiff_t;
enum class Change { Keep, Remove, Add };

enum class TokenKind { Code, Directive, LineComment, BlockComment, Continuation };

struct Token
{
    std::string_view Text;
    TokenKind Kind;
    bool Separated;

    bool operator==(const Token& other) const { return Text == other.Text && Kind == other.Kind; }
};

bool WordCharacter(char ch)
{
    const auto byte = static_cast<unsigned char>(ch);
    return std::isalnum(byte) || ch == '_' || byte >= 128;
}

std::size_t LogicalLineEnd(std::string_view source)
{
    for (auto end = source.find('\n'); end != std::string_view::npos; end = source.find('\n', end + 1))
    {
        const auto last = end && source[end - 1] == '\r' ? end - 1 : end;
        if (!last || source[last - 1] != '\\')
            return last;
    }
    return source.size();
}

std::size_t LiteralSize(std::string_view source)
{
    std::size_t start = 0;
    if (source.substr(0, 2) == "u8")
        start = 2;
    else if (source.front() == 'u' || source.front() == 'U' || source.front() == 'L')
        start = 1;
    if (start == source.size())
        return 0;

    std::size_t end = 0;
    if (source.substr(start, 2) == "R\"")
    {
        const auto open = source.find('(', start + 2);
        if (open == std::string_view::npos)
            return source.size();
        const auto close = ')' + std::string(source.substr(start + 2, open - start - 2)) + '"';
        const auto closing = source.find(close, open + 1);
        end = closing == std::string_view::npos ? source.size() : closing + close.size();
    }
    else if (const auto quote = source[start]; quote == '"' || quote == '\'')
    {
        end = start + 1;
        while (end < source.size())
        {
            const auto ch = source[end++];
            if (ch == quote)
                break;
            if (ch == '\\' && end < source.size())
                ++end;
        }
    }
    else
        return 0;

    while (end < source.size() && WordCharacter(source[end]))
        ++end;
    return end;
}

std::size_t TokenSize(std::string_view source)
{
    if (const auto literal = LiteralSize(source))
        return literal;
    if (source.substr(0, 2) == "//")
        return LogicalLineEnd(source);
    if (source.substr(0, 2) == "/*")
    {
        const auto end = source.find("*/", 2);
        return end == std::string_view::npos ? source.size() : end + 2;
    }
    const auto digit = [](unsigned char ch) { return std::isdigit(ch) != 0; };
    if (digit(source.front()) || (source.front() == '.' && source.size() > 1 && digit(source[1])))
    {
        std::size_t end = 1;
        for (; end < source.size(); ++end)
        {
            const char ch = source[end];
            if (WordCharacter(ch) || ch == '.' || (ch == '\'' && end + 1 < source.size() && WordCharacter(source[end + 1])) ||
                ((ch == '+' || ch == '-') && std::string_view("eEpP").find(source[end - 1]) != std::string_view::npos))
                continue;
            break;
        }
        return end;
    }
    if (WordCharacter(source.front()))
    {
        std::size_t end = 1;
        while (end < source.size() && WordCharacter(source[end]))
            ++end;
        return end;
    }
    if (source.substr(0, 3) == "<::" && (source.size() == 3 || (source[3] != ':' && source[3] != '>')))
        return 1;
    for (const std::string_view op : {"%:%:", "<<=", ">>=", "<=>", "->*", "...", "::", ".*", "->", "++", "--", "<<", ">>",
                                     "<=", ">=", "==", "!=", "&&", "||", "*=", "/=", "%=", "+=", "-=", "&=", "^=", "|=",
                                     "##", "<:", ":>", "<%", "%>", "%:"})
        if (source.substr(0, op.size()) == op)
            return op.size();
    return 1;
}

std::vector<Token> SourceTokens(std::string_view source)
{
    std::vector<Token> tokens;
    bool lineStart = true;
    while (!source.empty())
    {
        bool separated = false;
        while (!source.empty() && std::isspace(static_cast<unsigned char>(source.front())))
        {
            lineStart = lineStart || source.front() == '\n';
            separated = true;
            source.remove_prefix(1);
        }
        if (source.empty())
            break;

        auto kind = TokenKind::Code;
        std::size_t size = 0;
        if (lineStart && (source.front() == '#' || source.substr(0, 2) == "%:"))
        {
            kind = TokenKind::Directive;
            size = LogicalLineEnd(source);
        }
        else if (source.substr(0, 2) == "\\\n" || source.substr(0, 3) == "\\\r\n")
        {
            kind = TokenKind::Continuation;
            size = source[1] == '\r' ? 3 : 2;
        }
        else
        {
            if (source.substr(0, 2) == "//")
                kind = TokenKind::LineComment;
            else if (source.substr(0, 2) == "/*")
                kind = TokenKind::BlockComment;
            size = TokenSize(source);
        }
        const auto text = source.substr(0, size);
        tokens.push_back({text, kind, separated});
        if (kind == TokenKind::BlockComment)
            lineStart = lineStart || text.find('\n') != std::string_view::npos;
        else if (kind != TokenKind::Continuation)
            lineStart = false;
        source.remove_prefix(size);
    }
    return tokens;
}

std::string RenderTokens(const std::vector<Token>& tokens, std::size_t first, std::size_t end)
{
    std::string source;
    for (auto i = first; i < end; ++i)
    {
        const auto& token = tokens[i];
        if (i != first)
        {
            const auto& previous = tokens[i - 1];
            if (previous.Kind == TokenKind::Directive || previous.Kind == TokenKind::LineComment || token.Kind == TokenKind::Directive)
                source += '\n';
            else if (token.Separated)
            {
                auto joined = std::string(previous.Text);
                joined += token.Text;
                if (TokenSize(joined) != previous.Text.size() ||
                    (previous.Text == "." && token.Text == ".") || (previous.Text == "<" && token.Text == "::") ||
                    previous.Kind == TokenKind::Continuation || token.Kind == TokenKind::Continuation)
                    source += ' ';
            }
        }
        source += token.Text;
    }
    return source;
}

bool FromInsertion(const std::vector<Index>& previous, Index column)
{
    return column == 0 || (column < static_cast<Index>(previous.size()) &&
        previous[column - 1] < previous[column]);
}

std::vector<Change> CompareTokens(const std::vector<Token>& before, const std::vector<Token>& after, std::size_t first)
{
    if (before.size() == first)
        return std::vector<Change>(after.size() - first, Change::Add);
    if (after.size() == first)
        return std::vector<Change>(before.size() - first, Change::Remove);

    const auto oldSize = static_cast<Index>(before.size() - first);
    const auto newSize = static_cast<Index>(after.size() - first);
    // Myers' algorithm stores the furthest match on each diagonal to recover the shortest edit script.
    std::vector<std::vector<Index>> trace;
    for (Index distance = 0;; ++distance)
    {
        auto& row = trace.emplace_back(distance + 1);
        for (Index column = 0; column <= distance; ++column)
        {
            Index x = 0;
            if (distance != 0)
            {
                const auto& previous = trace[distance - 1];
                x = FromInsertion(previous, column) ? previous[column] : previous[column - 1] + 1;
            }
            Index y = x - (2 * column - distance);
            while (x < oldSize && y < newSize && before[first + x] == after[first + y])
            {
                ++x;
                ++y;
            }
            row[column] = x;
            if (x < oldSize || y < newSize)
                continue;

            std::vector<Change> changes;
            for (Index step = distance; step > 0; --step)
            {
                const auto& previous = trace[step - 1];
                const Index column = (x - y + step) / 2;
                const bool insert = FromInsertion(previous, column);
                const Index previousColumn = insert ? column : column - 1;
                const Index previousX = previous[previousColumn];
                const Index previousY = previousX - (2 * previousColumn - (step - 1));
                const Index kept = insert ? x - previousX : y - previousY;
                changes.insert(changes.end(), kept, Change::Keep);
                changes.push_back(insert ? Change::Add : Change::Remove);
                x = previousX;
                y = previousY;
            }
            changes.insert(changes.end(), x, Change::Keep);
            std::reverse(changes.begin(), changes.end());
            return changes;
        }
    }
}

}

std::string CompactSource(std::string_view source)
{
    const auto tokens = SourceTokens(source);
    return RenderTokens(tokens, 0, tokens.size());
}

std::string_view FindFunctionBody(std::string_view definition, std::string_view name)
{
    std::string_view previous;
    std::size_t opening = std::string_view::npos;
    std::size_t closing = std::string_view::npos;
    std::size_t depth = 0;
    bool sawDeclarator = false;
    for (const auto& token : SourceTokens(definition))
    {
        if (token.Kind != TokenKind::Code)
            continue;
        if (previous == name && token.Text == "(" && opening == std::string_view::npos)
            sawDeclarator = true;
        if (token.Text == "{" || token.Text == "<%")
        {
            if (depth++ == 0)
            {
                if (!sawDeclarator || opening != std::string_view::npos)
                    return {};
                opening = token.Text.data() - definition.data();
            }
        }
        else if (token.Text == "}" || token.Text == "%>")
        {
            if (!depth)
                return {};
            if (--depth == 0)
                closing = token.Text.data() - definition.data() + token.Text.size();
        }
        previous = token.Text;
    }
    if (depth || closing == std::string_view::npos ||
        definition.find_first_not_of(" \t\r\n", closing) != std::string_view::npos)
        return {};
    return definition.substr(opening, closing - opening);
}

std::size_t FindLeadingPropertyAnnotation(std::string_view beforeDeclaration)
{
    const auto tokens = SourceTokens(beforeDeclaration);
    std::size_t depth = 0;
    bool foundOpening = false;
    for (auto token = tokens.rbegin(); token != tokens.rend(); ++token)
    {
        if (token->Kind == TokenKind::Directive)
            break;
        if (token->Kind != TokenKind::Code)
            continue;
        if (foundOpening)
        {
            if (token->Text == "UPROPERTY")
                return token->Text.data() - beforeDeclaration.data();
            break;
        }
        if (token->Text == ")")
            ++depth;
        else if (!depth)
            break;
        else if (token->Text == "(" && --depth == 0)
            foundOpening = true;
    }
    return beforeDeclaration.size();
}

std::vector<SourceChange> SourceChanges(const SourceEdit& edit)
{
    auto splitLines = [](std::string_view text) {
        std::vector<std::string> lines;
        std::size_t pos = 0;
        while (pos < text.size())
        {
            const auto nl = text.find('\n', pos);
            if (nl == std::string_view::npos)
            {
                lines.emplace_back(text.substr(pos));
                break;
            }
            lines.emplace_back(text.substr(pos, nl - pos));
            pos = nl + 1;
        }
        return lines;
    };
    auto before = splitLines(edit.Before);
    auto after = splitLines(edit.After);
    std::size_t first = 0;
    while (first < before.size() && first < after.size() && before[first] == after[first])
        ++first;
    while (before.size() > first && after.size() > first && before.back() == after.back())
    {
        before.pop_back();
        after.pop_back();
    }
    auto joinLines = [](const std::vector<std::string>& lines, std::size_t start) {
        std::string out;
        for (std::size_t i = start; i < lines.size(); ++i)
        {
            if (i > start)
                out += '\n';
            out += lines[i];
        }
        return out;
    };
    auto removed = joinLines(before, first);
    auto added = joinLines(after, first);
    if (removed.empty() && added.empty())
        return {};
    return {{std::move(removed), std::move(added)}};
}

namespace
{
fs::path FindExecutableInPath(const char* name)
{
    std::error_code ec;
    const char* pathEnv = std::getenv("PATH");
    if (!pathEnv)
        return {};
    const std::string paths(pathEnv);
#ifdef _WIN32
    constexpr char sep = ';';
#else
    constexpr char sep = ':';
#endif
    std::size_t start = 0;
    while (start <= paths.size())
    {
        const auto end = paths.find(sep, start);
        const auto dir = paths.substr(start, end == std::string::npos ? std::string::npos : end - start);
        if (!dir.empty())
        {
            const auto candidate = fs::u8path(dir) / name;
            if (fs::is_regular_file(candidate, ec))
                return fs::canonical(candidate, ec);
        }
        if (end == std::string::npos)
            break;
        start = end + 1;
    }
    return {};
}
}

SourceEdit EditSource(const fs::path& path, std::string_view oldCode, std::string_view newCode)
{
    const auto& project = ActiveProject();
    const auto target = project.Resolve(path);
    auto before = ReadBytes(target);
    std::size_t matchStart = before.find(oldCode);
    std::size_t matchLen = oldCode.size();
    const bool exactUnique = !oldCode.empty() && matchStart != std::string::npos &&
                             before.find(oldCode, matchStart + 1) == std::string::npos;
    if (!exactUnique)
    {
        const auto fileTokens = SourceTokens(before);
        const auto queryTokens = SourceTokens(oldCode);
        std::size_t hits = 0;
        if (!queryTokens.empty() && queryTokens.size() <= fileTokens.size())
        {
            for (std::size_t i = 0; i + queryTokens.size() <= fileTokens.size(); ++i)
            {
                bool equal = true;
                for (std::size_t j = 0; j < queryTokens.size(); ++j)
                {
                    if (fileTokens[i + j].Kind != queryTokens[j].Kind ||
                        fileTokens[i + j].Text != queryTokens[j].Text)
                    {
                        equal = false;
                        break;
                    }
                }
                if (equal)
                {
                    ++hits;
                    if (hits > 1)
                        break;
                    const auto& first = fileTokens[i].Text;
                    const auto& last = fileTokens[i + queryTokens.size() - 1].Text;
                    matchStart = static_cast<std::size_t>(first.data() - before.data());
                    matchLen = static_cast<std::size_t>((last.data() + last.size()) - first.data());
                }
            }
        }
        if (hits != 1)
            throw std::runtime_error("The old C++ fragment must match exactly once.");
    }
    auto after = before;
    after.replace(matchStart, matchLen, newCode);
    return {target, std::move(before), std::move(after)};
}

void ApplySourceEdit(const SourceEdit& edit, const std::string& plan)
{
    const auto& project = ActiveProject();
    const auto path = project.Resolve(edit.Path);
    const auto targetUnchanged = [&]
    {
        return edit.Create ? !fs::exists(fs::symlink_status(path)) : ReadBytes(path) == edit.Before;
    };
    if (path != edit.Path || !targetUnchanged())
        throw std::runtime_error("The source changed before the edit could be written.");
    auto temporary = path;
    temporary += "." + plan + ".tmp";
    try
    {
        std::ofstream output(temporary, std::ios::binary | std::ios::trunc);
        output.exceptions(std::ios::badbit | std::ios::failbit);
        output.write(edit.After.data(), static_cast<std::streamsize>(edit.After.size()));
        output.close();
        static const fs::path clangFormat = FindExecutableInPath(
#ifdef _WIN32
            "clang-format.exe"
#else
            "clang-format"
#endif
        );
        if (!clangFormat.empty())
        {
            const auto log = project.Scratch() / ("format-" + plan + ".log");
            RunTool(clangFormat, {"-i", "--assume-filename=" + path.generic_u8string(), temporary.generic_u8string()},
                    project.Root, log);
        }
        if (!edit.Create)
            fs::permissions(temporary, fs::status(path).permissions());
        if (project.Resolve(path) != path || !targetUnchanged())
            throw std::runtime_error("The source changed before commit.");
#ifdef _WIN32
        const DWORD flags = MOVEFILE_WRITE_THROUGH | (edit.Create ? 0 : MOVEFILE_REPLACE_EXISTING);
        if (!MoveFileExW(temporary.c_str(), path.c_str(), flags))
            throw std::system_error(GetLastError(), std::system_category(), "Write C++ source");
#else
        if (edit.Create)
        {
            fs::create_hard_link(temporary, path);
            std::error_code error;
            fs::remove(temporary, error);
        }
        else
            fs::rename(temporary, path);
#endif
    }
    catch (...)
    {
        std::error_code error;
        fs::remove(temporary, error);
        throw;
    }
}
}

namespace WinyunqCodeSytle
{
namespace Internal
{
nlohmann::json ApplyAndFormatEdits(const std::vector<SourceEdit>& edits)
{
    bool changed = false;
    nlohmann::json files = nlohmann::json::array();
    nlohmann::json diff = nlohmann::json::array();
    for (const auto& edit : edits)
    {
        if (edit.Before == edit.After)
            continue;
        changed = true;
        ApplySourceEdit(edit, "direct");
        files.push_back(edit.Path.lexically_relative(ActiveProject().Root).generic_u8string());
        for (const auto& c : SourceChanges(edit))
            diff.push_back({{"removed", c.Removed}, {"added", c.Added}});
    }
    return {{"status", changed ? "applied" : "unchanged"}, {"files", std::move(files)}, {"diff", std::move(diff)}};
}
}

std::string EditSource(std::string_view path, std::string_view oldCode, std::string_view newCode)
{
    const auto edit = Internal::EditSource(fs::u8path(std::string(path)), oldCode, newCode);
    return Internal::ApplyAndFormatEdits({edit}).dump();
}
}
