#include "tables.hpp"

namespace steam_tables
{
extern "C" int findInValueMap4B(int key) noexcept
{
    const auto* row = lookup(valueMap4B, key);
    if (row)
        return row->value;
    return 0;
}
}
