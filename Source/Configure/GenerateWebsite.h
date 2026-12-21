/// @file
/// @brief 从源码和 Doxygen 注释一键生成多语言静态 API 文档网站。
/// @details 按 Docs/McpDocumentation.json 区分对外公开接口（user）与完整内部实现（developer），解决代码与文档脱节的问题。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 为当前激活项目生成静态 API 文档网页。
/// @details 按 Docs/McpDocumentation.json 配置运行 Doxygen，并将多语言 HTML 渲染到 Saved/Documentation/Website；可选同步提交并推送到文档分支。
/// @param audience 文档受众："user" 导出公开头文件，"developer" 导出完整源码；为空时默认 "developer"。
/// @param publish 为 true 时同步调用 @ref PublishWebsite 提交并推送到配置的文档分支。
/// @return JSON 字符串，包含输出目录、生成声明数与发布状态。
/// @pre 调用前需先通过 @ref SelectProject 配置激活项目。
/// @see PublishWebsite
/// @code{.cpp}
/// std::string report = GenerateWebsite("user", false);
/// @endcode
std::string GenerateWebsite(std::string_view audience = "developer", bool publish = false);
}
