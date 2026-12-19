#include "tables.hpp"

namespace steam_tables
{
extern "C" int findInValueMap6A(int key) noexcept
{
    const auto* row = lookup(valueMap6A, key);
    if (row)
        return row->value;
    return 0;
}
}
