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
 * @brief 无条件切换当前会话的全局激活项目根目录。
 * @details 更新全局项目上下文并重置旧项目索引；后续所有读写删接口均默认相对此目录解析路径。
 * @param projectRoot 目标项目根目录路径。
 * @post 全局激活项目切换为规范化后的 projectRoot，旧索引缓存被清空。
 * @pre projectRoot 非空且指向实际存在的目录。
 * @pre 目标根目录下存在 Source/ 子目录。
 * @pre 系统 PATH 中可执行 doxygen（或已预先配置可执行路径）。
 * @return JSON 字符串，包含 status 与规范化后的 project 根路径。
 * @see FindSymbols
 * @see GenerateWebsite
 * @warning 零运行期防御校验；违背任一前置条件将直接触发路径解析失败或运行期异常，后果由调用方自行承担。
**/
std::string SelectProject(std::string_view projectRoot);
}
