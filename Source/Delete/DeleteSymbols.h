/**
 * @file
 * @brief 对形成无外部引用孤岛的一个或多个 C++ 符号执行原子删除。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 在目标集合构成孤岛（无外部引用）时，一次性删除全部声明、定义与前置注释。
 * @details 同批次目标之间的互相引用不计为外部引用；若仍存在外部引用则保持文件不变并返回剩余引用点。
 * @param targetsJson 单个符号标识字符串，或包含多个符号标识的 JSON 字符串数组。
 * @pre 当前会话已激活项目，每个目标均唯一匹配 Source/ 下的符号，环境可用 Clang 工具链解析项目引用。
 * @post 无外部引用时，目标声明、定义与前置注释原子移除并落盘；存在外部引用时文件保持不变。
 * @return JSON 字符串；孤岛删除成功返回 status、files 与 diff，仍有外部引用时返回 status=referenced 与 remaining_references。
 * @see FindReferences
 * @see DeleteCodeFragment
**/
std::string DeleteSymbols(std::string_view targetsJson);
}
