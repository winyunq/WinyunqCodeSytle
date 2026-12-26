/**
 * @file
 * @brief 从源码与 Doxygen 注释增量生成多语言静态 API 文档网站。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 为当前激活项目增量生成多语言静态 API 文档网站。
 * @details 按视图缓存 Doxygen 索引，仅对变更源码执行增量解析，内容未变的页面跳过落盘。
 * @param audience 文档受众视图，取值 user、developer 或 both。
 * @param publish 为 true 时将生成结果提交并推送到文档分支。
 * @pre 当前会话已激活项目；Docs/McpDocumentation.json（若存在）符合站点配置格式。
 * @post 站点页面与 manifest.json 写入输出目录；publish 为 true 时同步推送文档分支。
 * @return 含输出目录、声明数量、文件清单与发布状态的 JSON 字符串。
 * @see PublishWebsite
**/
std::string GenerateWebsite(std::string_view audience = "developer", bool publish = false);
}
