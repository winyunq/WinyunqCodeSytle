#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace WinyunqCodeSytle
{
/// One source location where a C++ symbol is referenced.
struct Reference
{
    /// Source file containing the reference.
    std::string File;
    /// 1-based line number of the reference.
    unsigned Line;
    /// 1-based column number of the reference.
    unsigned Column;
    /// Symbol name that was matched.
    std::string Symbol;
};

/// Find all places in the active project where a C++ symbol is used.
/// @param symbol Symbol name or qualified name string (e.g. "FindReferences" or "WinyunqCodeSytle::FindReferences").
/// @return Sorted, deduplicated list of source locations referencing the symbol; empty if unused.
std::vector<Reference> FindReferences(std::string_view symbol);
}
