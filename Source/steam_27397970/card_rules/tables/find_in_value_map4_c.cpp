#include "tables.hpp"

namespace steam_tables
{
extern "C" int findInValueMap4C(int key) noexcept
{
    const auto* row = lookup(valueMap4C, key);
    if (row)
        return row->value;
    return 0;
}
}
