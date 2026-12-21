#include "DeleteDocumentation.h"
#include "Internal/Core.h"

namespace WinyunqCodeSytle::Internal
{
SourceEdit DeleteDocumentation(const Symbol& symbol)
{
    return EditDocumentation(symbol, {});
}
}

namespace WinyunqCodeSytle
{
std::string DeleteDocumentation(std::string_view symbol)
{
    SetActiveIndex(ActiveProject().Index());
    const auto sym = Internal::SelectSymbol(symbol);
    const auto edit = Internal::DeleteDocumentation(sym);
    return Internal::ApplyAndFormatEdits({edit}).dump();
}
}
