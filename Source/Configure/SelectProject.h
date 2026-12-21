/**
 * @file
 * @brief 统一切换当前会话的全局激活项目，避免每个接口重复传递项目根路径。
 * @details 其他读写删接口默认相对当前项目根目录定位文件并共享其符号索引；切换项目时自动清空旧索引缓存。
 **/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 切换当前会话的全局激活项目根目录。
 * @details 后续所有读写删接口均默认基于此项目根目录定位文件；切换项目时自动重置旧项目的索引状态。
 * @param projectRoot 目标项目根目录路径；为空或目录不存在时抛出异常。
 * @return JSON 字符串，包含选中状态与规范化后的项目根路径。
 * @see FindSymbols
 * @see GenerateWebsite
 **/
std::string SelectProject(std::string_view projectRoot);
}
