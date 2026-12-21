/**
 * @file
 * @brief 在项目中按名称或签名快速检索 C++ 符号，解决重载消歧与定位声明文件的问题。
 * @details 返回所有候选符号的唯一索引标识、完整签名与声明行号，作为后续读取或编辑操作的精确入口。
 **/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 按短名、限定名、签名或索引标识搜索当前项目中的 C++ 符号。
 * @details 用于在读取或修改前精确定位目标声明并消歧同名重载。
 * @param query 待搜索的符号短名、限定名、完整签名或索引标识；为空时返回空列表。
 * @pre 调用前需先选定激活项目。
 * @return JSON 字符串，包含去重后的匹配符号列表及其声明路径与行号。
 * @see FindReferences
 * @see ReadDeclaration
 **/
std::string FindSymbols(std::string_view query);
}
