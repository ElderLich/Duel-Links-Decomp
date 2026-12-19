#include "tables.hpp"

namespace steam_tables
{
extern "C" int findInValueMap126A(int key) noexcept
{
    const auto* row = lookup(valueMap126A, key);
    if (row)
        return row->value;
    return 0;
}
}
