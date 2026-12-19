#include "tables.hpp"

namespace steam_tables
{
extern "C" int findInValueMap4A(int key) noexcept
{
    const auto* row = lookup(valueMap4A, key);
    if (row)
        return row->value;
    return 0;
}
}
