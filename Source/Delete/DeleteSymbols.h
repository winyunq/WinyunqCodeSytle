/**
 * @file
 * @brief 在确保无外部引用的前提下，一次性清理符号的声明、定义及前置注释。
 * @details 删除前核查全项目引用，杜绝删完符号导致工程无法编译；支持批量删除互相引用的死代码。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 核查无外部引用后，一次性删除一个或多个 C++ 符号的声明、定义与前置注释并落盘。
 * @details 同批次目标间的互相引用不阻塞删除；若检测到外部引用则保留文件不动并返回全部剩余引用点。
 * @param targetsJson 单个符号标识字符串，或包含多个符号标识的 JSON 字符串数组。
 * @post 无外部引用时，所有目标符号的声明、定义与前置注释被原子删除并落盘；存在外部引用时文件保持不变。
 * @pre 已通过 SelectProject 选定有效的激活项目。
 * @pre targetsJson 非空，为单个合法符号标识或非空 JSON 字符串数组。
 * @pre 每个目标均唯一匹配当前项目 Source/ 下的一个符号。
 * @pre 项目编译单元可被当前 Clang 工具链正常解析，目标文件磁盘可写。
 * @return JSON 字符串；删除成功返回 status、files 与 diff，仍有外部引用时返回 status=referenced 与 remaining_references。
 * @see FindReferences
 * @see DeleteCodeFragment
 * @warning 零编译后验证与撤销栈；工具链未覆盖的宏拼接或外部模块引用无法被检出，误删导致的链接或编译失败由调用方自行承担。
**/
std::string DeleteSymbols(std::string_view targetsJson);
}
