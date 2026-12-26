/**
 * @file
 * @brief 在不打开整个源文件的前提下，精确获取指定 C++ 符号的声明签名与位置。
 * @details 适用于快速确认函数参数、返回类型或类声明，减少上下文噪音。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 无条件提取指定 C++ 符号的声明签名与声明位置。
 * @details 直接读取目标符号的精简声明文本、相对路径与 1-based 行号，不加载整份文件。
 * @param symbol 目标符号名、限定名、签名或索引标识。
 * @post 返回该符号的精简声明文本与定位信息；不修改任何文件。
 * @pre 已通过 SelectProject 选定有效的激活项目。
 * @pre symbol 非空且在当前项目索引中唯一匹配一个符号（存在重载时必须传入限定名、签名或索引标识）。
 * @pre 目标符号在索引中具备有效源码位置。
 * @return JSON 字符串，包含 symbol、path、line 与 declaration。
 * @see FindSymbols
 * @see ReadDefinition
 * @warning 零模糊猜测与歧义兜底；目标不存在或匹配多个重载时直接中断，后果由调用方自行承担。
**/
std::string ReadDeclaration(std::string_view symbol);
}
