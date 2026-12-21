/// @file
/// @brief 以语义边界安全修改 C++ 函数签名、函数体或向类内新增成员。
/// @details 借助 Clang AST 同步更新声明与定义并校验语法，解决纯文本替换容易错位或漏改头文件的问题。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 同步修改指定 C++ 函数的声明与定义签名并落盘。
/// @details 保持头文件声明与源文件定义的参数列表一致，并自动清理已移除参数对应的参数注释。
/// @param signatureJson 描述函数改名或参数增删改的 JSON 对象。
/// @param symbol 目标函数名、限定名、签名或索引标识，需唯一匹配。
/// @pre 调用前需先选定激活项目。
/// @return JSON 字符串，包含应用状态、变更文件列表与差异片段。
/// @see ReadDeclaration
/// @see EditFunctionBody
std::string EditFunctionSignature(std::string_view symbol, std::string_view signatureJson);

/// @brief 替换指定 C++ 函数的完整函数体并落盘。
/// @details 按函数体边界原地替换实现内容，保留函数签名与周边代码格式。
/// @param body 替换后的完整函数体文本，需包含外层花括号。
/// @param symbol 目标函数名、限定名、签名或索引标识，需唯一匹配。
/// @pre 调用前需先选定激活项目。
/// @return JSON 字符串，包含应用状态、变更文件列表与差异片段。
/// @see ReadDefinition
/// @see EditFunctionSignature
std::string EditFunctionBody(std::string_view symbol, std::string_view body);

/// @brief 在指定类或结构体内新增一条成员声明并落盘。
/// @details 按目标类型的原有缩进插入新成员，并在落盘前校验更新后的语法有效性。
/// @param declaration 待插入的完整 C++ 成员声明。
/// @param typeName 目标类或结构体名称、限定名或索引标识，需唯一匹配。
/// @pre 调用前需先选定激活项目。
/// @return JSON 字符串，包含应用状态、变更文件列表与差异片段。
/// @see ReadTypeMembers
std::string AddMember(std::string_view typeName, std::string_view declaration);
}
