#pragma once

#include "Configure/NativeProject.h"

#include <string_view>

namespace WinyunqCodeSytle
{
struct SourceEdit
{
    fs::path Path;
    std::string Before;
    std::string After;
    bool Create = false;
};

struct SourceChange
{
    std::string Removed;
    std::string Added;
};

std::string CompactSource(std::string_view source);
std::string_view FindFunctionBody(std::string_view definition, std::string_view name);
std::size_t FindLeadingPropertyAnnotation(std::string_view beforeDeclaration);
std::vector<SourceChange> SourceChanges(const SourceEdit& edit);

/// Preview an exact, unique source fragment edit against the current file.
SourceEdit EditSource(const NativeProject& project, const fs::path& path,
                      std::string_view oldCode, std::string_view newCode);

/// Apply an approved source edit if the file still matches its preview snapshot.
void ApplySourceEdit(const NativeProject& project, const SourceEdit& edit, const std::string& plan);
}
