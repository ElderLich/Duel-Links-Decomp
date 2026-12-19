#include "tables.hpp"

namespace steam_tables
{
extern "C" int findInValueMap80A(int key) noexcept
{
    const auto* row = lookup(valueMap80A, key);
    if (row)
        return row->value;
    return 0;
}
}
