/// @file
/// @brief 从源码和 Doxygen 注释一键生成多语言静态 API 文档网站。
/// @details 按 Docs/McpDocumentation.json 区分对外公开接口（user）与完整内部实现（developer），解决代码与文档脱节的问题。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 为当前激活项目生成静态 API 文档网站。
/// @details 按项目文档配置区分对外公开接口与完整内部实现，生成多语言静态页面；可选同步发布到文档分支。
/// @param audience 文档受众，支持 user 或 developer；为空时默认 developer。
/// @param publish 为 true 时在生成后同步发布到配置的文档分支。
/// @pre 调用前需先选定激活项目。
/// @return JSON 字符串，包含输出目录、导出声明数量及发布结果。
/// @see PublishWebsite
std::string GenerateWebsite(std::string_view audience = "developer", bool publish = false);
}
