#include "tables.hpp"

namespace steam_tables
{
extern "C" int findInValueMap41A(int key) noexcept
{
    const auto* row = lookup(valueMap41A, key);
    if (row)
        return row->value;
    return 0;
}
}
