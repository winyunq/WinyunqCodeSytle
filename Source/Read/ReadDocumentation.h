/**
 * @file
 * @brief 读取 C++ 符号或头文件上的结构化 Doxygen 注释。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 解析指定 C++ 符号或头文件的 Doxygen 注释字段。
 * @param symbol 唯一命中目标的符号标识或头文件相对路径。
 * @pre 当前会话已激活项目。
 * @return 含 symbol、path、line 与 documentation 结构化对象的 JSON 字符串。
 * @see EditDocumentation
 * @see DeleteDocumentation
**/
std::string ReadDocumentation(std::string_view symbol);
}
