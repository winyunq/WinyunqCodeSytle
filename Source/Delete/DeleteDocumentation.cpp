#include "DeleteDocumentation.h"

namespace WinyunqCodeSytle
{
SourceEdit DeleteDocumentation(const Symbol& symbol)
{
    return EditDocumentation(symbol, {});
}
}
