#include "PublishWebsite.h"
#include "Internal/Core.h"

#include <regex>
#include <stdexcept>
#include <system_error>

namespace WinyunqCodeSytle::Internal
{
namespace
{
struct GitResult
{
    int Code;
    std::string Text;
};

std::string Trim(std::string text)
{
    while (!text.empty() && (text.back() == '\n' || text.back() == '\r' || text.back() == ' '))
        text.pop_back();
    return text;
}

GitResult Git(const fs::path& directory, const fs::path& log, std::vector<std::string> arguments)
{
    const auto code = RunTool("git", arguments, directory, log);
    return {code, Trim(ReadBytes(log))};
}
}

nlohmann::json PublishWebsiteJson(const fs::path& output, const std::string& branch, const std::string& remoteName)
{
    const auto& project = ActiveProject();
    if (!std::regex_match(branch, std::regex("[A-Za-z0-9][A-Za-z0-9._/-]*")))
        throw std::runtime_error("Invalid documentation branch name: " + branch);
    if (!fs::is_regular_file(output / "index.html"))
        throw std::runtime_error("Generate the website before publishing it.");

    const auto git = [&](const fs::path& directory, std::vector<std::string> arguments) {
        static int sequence = 0;
        return Git(directory, project.Scratch() / ("git-" + std::to_string(++sequence) + ".log"), std::move(arguments));
    };
    const auto checked = [&](const fs::path& directory, std::vector<std::string> arguments) {
        auto result = git(directory, arguments);
        if (result.Code != 0)
            throw std::runtime_error("git " + arguments.front() + " failed: " + result.Text);
        return result.Text;
    };

    if (git(project.Root, {"rev-parse", "--show-toplevel"}).Code != 0)
        throw std::runtime_error("The project is not inside a git repository.");
    const auto head = git(project.Root, {"rev-parse", "--short", "HEAD"});
    const bool hasRemote = git(project.Root, {"remote", "get-url", remoteName}).Code == 0;
    if (hasRemote)
        git(project.Root, {"fetch", remoteName, branch});
    const bool local = git(project.Root, {"rev-parse", "--verify", "--quiet", "refs/heads/" + branch}).Code == 0;
    const bool remote = git(project.Root, {"rev-parse", "--verify", "--quiet", "refs/remotes/" + remoteName + "/" + branch}).Code == 0;

    const auto tree = project.Scratch() / "documentation-branch";
    std::error_code ignored;
    fs::remove_all(tree, ignored);
    git(project.Root, {"worktree", "prune"});
    nlohmann::json result;
    try
    {
        if (local)
        {
            checked(project.Root, {"worktree", "add", "--force", tree.generic_u8string(), branch});
            if (remote && git(tree, {"merge", "--ff-only", remoteName + "/" + branch}).Code != 0)
                throw std::runtime_error("Local " + branch + " branch has diverged from " + remoteName + "/" + branch + ".");
        }
        else if (remote)
            checked(project.Root, {"worktree", "add", "-b", branch, tree.generic_u8string(), remoteName + "/" + branch});
        else
        {
            checked(project.Root, {"worktree", "add", "--detach", tree.generic_u8string()});
            checked(tree, {"checkout", "--orphan", branch});
        }

        for (const auto& entry : fs::directory_iterator(tree))
            if (entry.path().filename() != ".git")
                fs::remove_all(entry.path());
        fs::copy(output, tree, fs::copy_options::recursive | fs::copy_options::overwrite_existing);
        checked(tree, {"add", "-A", "-f"});

        result = {{"branch", branch}, {"status", "unchanged"}};
        if (git(tree, {"diff", "--cached", "--quiet"}).Code != 0 || (!local && !remote))
        {
            checked(tree, {"commit", "-q", "-m",
                           "Update documentation" + (head.Code == 0 ? " for " + head.Text : std::string())});
            result["status"] = "committed";
            result["commit"] = checked(tree, {"rev-parse", "--short", "HEAD"});
        }
        if (hasRemote)
        {
            const auto pushed = git(tree, {"push", "-u", remoteName, branch});
            if (pushed.Code == 0)
            {
                if (result["status"] == "committed")
                    result["status"] = "published";
            }
            else
                result["push_error"] = pushed.Text;
        }
        else
            result["push_error"] = "The repository has no " + remoteName + " remote.";
    }
    catch (...)
    {
        git(project.Root, {"worktree", "remove", "--force", tree.generic_u8string()});
        throw;
    }
    git(project.Root, {"worktree", "remove", "--force", tree.generic_u8string()});
    return result;
}
}

namespace WinyunqCodeSytle
{
std::string PublishWebsite(std::string_view outputDir, std::string_view branch, std::string_view remoteName)
{
    return Internal::PublishWebsiteJson(fs::u8path(std::string(outputDir)), std::string(branch),
                                        std::string(remoteName)).dump();
}
}
