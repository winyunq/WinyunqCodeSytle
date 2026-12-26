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
 * @brief 按短名、限定名、签名或索引标识检索当前激活项目中的 C++ 符号。
 * @details 存在性查询接口，用于获取候选符号的精确标识、声明路径与行号，以消歧同名重载。
 * @param query 待检索的符号短名、限定名、完整签名或索引标识。
 * @post 返回全部去重后的匹配候选列表；未命中时返回空数组，不修改任何文件。
 * @pre 已通过 SelectProject 选定有效的激活项目。
 * @pre 项目 Source/ 下头文件可被正常索引。
 * @return JSON 字符串，包含 symbols 候选数组（id、name、kind、signature、path、line）。
 * @see FindReferences
 * @see ReadDeclaration
 * @warning 仅负责检索，不对后续使用目标的唯一性或合法性兜底；未选定激活项目时直接失败。
**/
std::string FindSymbols(std::string_view query);
}
