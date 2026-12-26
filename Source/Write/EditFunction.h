/**
 * @file
 * @brief 以语义边界安全修改 C++ 函数签名、函数体或向类内新增成员。
 * @details 同步更新声明与定义并校验语法，解决纯文本替换容易错位或漏改头文件的问题。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 同步修改指定 C++ 函数的声明与定义签名并落盘。
 * @details 按语法边界同步改写头文件声明与源文件定义，并清理被移除参数对应的 @param 注释。
 * @param signatureJson 描述改名或参数增删改的 JSON 对象字符串。
 * @param symbol 目标函数名、限定名、签名或索引标识。
 * @post 头文件声明、源文件定义及关联参数注释同步更新并落盘。
 * @pre 已通过 SelectProject 选定有效的激活项目。
 * @pre symbol 非空且唯一匹配一个位于 Source/ 下的函数声明。
 * @pre signatureJson 为合法 JSON 对象，所描述的参数类型、名称与默认值构成合法 C++ 签名。
 * @pre 目标声明与定义文件均可被当前 Clang 工具链解析且磁盘可写。
 * @return JSON 字符串，包含 status、files 与 diff。
 * @see ReadDeclaration
 * @see EditFunctionBody
 * @warning 零语义纠错与调用点自动迁移；不更新所有外部调用点，违背任一前置条件将直接失败或导致工程编译错误，后果由调用方自行承担。
**/
std::string EditFunctionSignature(std::string_view symbol, std::string_view signatureJson);

/**
 * @brief 原地替换指定 C++ 函数的完整函数体并落盘。
 * @details 按函数体花括号边界整块替换实现内容，保留函数签名与周边代码。
 * @param body 替换后的完整 C++ 函数体文本（必须包含外层花括号）。
 * @param symbol 目标函数名、限定名、签名或索引标识。
 * @post 目标函数体被原地替换为 body 并落盘。
 * @pre 已通过 SelectProject 选定有效的激活项目。
 * @pre symbol 非空且唯一匹配一个存在定义体的函数，且定义位于 Source/ 下。
 * @pre body 以 { 开头、以 } 结尾，并与原函数签名共同构成合法 C++ 函数体。
 * @pre 定义所在源文件在磁盘上可写且可被 Clang 正常解析。
 * @return JSON 字符串，包含 status、files 与 diff。
 * @see ReadDefinition
 * @see EditFunctionSignature
 * @warning 零语法补全与逻辑验证；传入非法函数体或未闭合括号将直接失败或破坏源码编译，后果由调用方自行承担。
**/
std::string EditFunctionBody(std::string_view symbol, std::string_view body);

/**
 * @brief 在指定类或结构体内末尾插入一条成员声明并落盘。
 * @details 按目标类体闭合边界直接插入新成员声明。
 * @param declaration 待插入的完整 C++ 成员声明文本。
 * @param typeName 目标类或结构体的名称、限定名或索引标识。
 * @post 新成员声明插入目标类体末尾并落盘。
 * @pre 已通过 SelectProject 选定有效的激活项目。
 * @pre typeName 非空且唯一匹配一个位于 Source/ 下的 class 或 struct 完整定义。
 * @pre declaration 为合法的单条 C++ 成员声明且以分号结尾，插入后仍处于目标类作用域内。
 * @pre 目标头文件可写且可被 Clang 正常解析。
 * @return JSON 字符串，包含 status、files 与 diff。
 * @see ReadTypeMembers
 * @warning 零命名冲突修复与头文件自动补全；缺少前置 include 或成员重名将直接导致编译失败，后果由调用方自行承担。
**/
std::string AddMember(std::string_view typeName, std::string_view declaration);
}
