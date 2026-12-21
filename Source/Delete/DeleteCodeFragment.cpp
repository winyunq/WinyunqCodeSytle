#include "DeleteCodeFragment.h"

namespace WinyunqCodeSytle
{
SourceEdit DeleteCodeFragment(const fs::path& path, std::string_view code)
{
    return EditSource(path, code, {});
}
}
