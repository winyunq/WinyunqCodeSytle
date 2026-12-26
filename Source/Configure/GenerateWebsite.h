/**
 * @file
 * @brief 从源码和 Doxygen 注释一键生成多语言静态 API 文档网站。
 * @details 按文档配置区分对外公开接口与完整内部实现，解决代码与文档脱节的问题。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 为当前激活项目无条件生成静态 API 文档网站。
 * @details 按项目文档配置生成对应受众的多语言静态站点；publish 为 true 时顺带推送到文档分支。
 * @param audience 目标文档受众标识，取值为 user 或 developer。
 * @param publish 是否在生成后同步发布到配置的文档分支。
 * @post 静态站点写入输出目录并刷新 manifest.json；publish 为 true 时同步提交并推送到文档分支。
 * @pre 已通过 SelectProject 选定有效的激活项目。
 * @pre audience 非空且严格取值为 user 或 developer。
 * @pre 项目 Docs/McpDocumentation.json（若存在）语法与字段结构合法。
 * @pre publish 为 true 时，目标项目为合法 Git 仓库且已配置目标远端与推送权限。
 * @return JSON 字符串，包含输出目录、导出声明数、文件清单与发布状态。
 * @see PublishWebsite
 * @warning 零运行期兜底与默认值回退；传入非法 audience 或未选定项目将直接失败，后果由调用方自行承担。
**/
std::string GenerateWebsite(std::string_view audience = "developer", bool publish = false);
}
