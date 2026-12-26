/**
 * @file
 * @brief 按语义边界修改 C++ 函数签名、函数体或向复合类型新增成员声明。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 同步更新指定 C++ 函数在头文件声明与源文件定义中的签名。
 * @details 同步改写声明与定义两处签名，并清理被移除参数对应的 @param 注释。
 * @param symbol 唯一命中目标函数的名称、限定名、签名或索引标识。
 * @param signatureJson 描述新函数名或参数声明列表的 JSON 对象字符串。
 * @pre 当前会话已激活项目，目标函数位于 Source/ 下，环境可用 Clang 工具链解析目标编译单元；新增参数已提前补齐对应 @param 注释。
 * @post 头文件声明、源文件定义及关联参数注释同步更新并落盘。
 * @return 含 status、files 与 diff 的 JSON 字符串。
 * @see ReadDeclaration
 * @see EditFunctionBody
**/
std::string EditFunctionSignature(std::string_view symbol, std::string_view signatureJson);

/**
 * @brief 按花括号边界原地替换指定 C++ 函数的完整函数体。
 * @param symbol 唯一命中已定义函数的名称、限定名、签名或索引标识。
 * @param body 包含外层花括号的完整 C++ 函数体文本。
 * @pre 当前会话已激活项目，目标函数定义位于 Source/ 下。
 * @post 目标函数体被替换为 body 并落盘，函数签名与周边代码保持不变。
 * @return 含 status、files 与 diff 的 JSON 字符串。
 * @see ReadDefinition
 * @see EditFunctionSignature
**/
std::string EditFunctionBody(std::string_view symbol, std::string_view body);

/**
 * @brief 在指定 class 或 struct 定义体末尾插入一条成员声明。
 * @param typeName 唯一命中目标 class 或 struct 的名称、限定名或索引标识。
 * @param declaration 以分号结尾的单条 C++ 成员声明文本。
 * @pre 当前会话已激活项目，目标类型完整定义位于 Source/ 下。
 * @post 成员声明插入目标类型闭合花括号之前并落盘。
 * @return 含 status、files 与 diff 的 JSON 字符串。
 * @see ReadTypeMembers
**/
std::string AddMember(std::string_view typeName, std::string_view declaration);
}
