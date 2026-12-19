#include "tables.hpp"

namespace steam_tables
{
extern "C" int findInValueMap53A(int key) noexcept
{
    const auto* row = lookup(valueMap53A, key);
    if (row)
        return row->value;
    return 0;
}
}
