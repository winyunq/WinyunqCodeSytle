#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief Generate the static API documentation website for the active project.
/// @details Runs Doxygen according to `Docs/McpDocumentation.json` (when present) and renders
/// multi-language HTML pages into `Saved/Documentation/Website`. Optionally commits and pushes
/// the generated site to the configured documentation branch.
/// @param audience Target audience: `"user"` for public headers or `"developer"` for full sources.
/// Defaults to `"developer"` when empty.
/// @param publish When `true`, also commits and pushes the generated site via @ref PublishWebsite.
/// @return JSON string describing output directory, generated page counts, and publication status.
/// @pre @ref SelectProject must have configured an active project before calling.
/// @see PublishWebsite
/// @code{.cpp}
/// std::string report = GenerateWebsite("user", false);
/// @endcode
/// @par 中文
/// 为当前激活项目生成静态 API 文档网页（输出至 `Saved/Documentation/Website`），支持按 `audience` 区分公开接口（`user`）或完整源码（`developer`），可选同步推送至文档分支。
std::string GenerateWebsite(std::string_view audience = "developer", bool publish = false);
}
