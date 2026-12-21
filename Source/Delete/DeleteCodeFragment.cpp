#include "DeleteCodeFragment.h"
#include "Internal/Core.h"

namespace WinyunqCodeSytle::Internal
{
SourceEdit DeleteCodeFragment(const fs::path& path, std::string_view code)
{
    return EditSource(path, code, {});
}
}

namespace WinyunqCodeSytle
{
std::string DeleteCodeFragment(std::string_view path, std::string_view code)
{
    const auto edit = Internal::DeleteCodeFragment(fs::u8path(std::string(path)), code);
    return Internal::ApplyAndFormatEdits({edit}).dump();
}
}
