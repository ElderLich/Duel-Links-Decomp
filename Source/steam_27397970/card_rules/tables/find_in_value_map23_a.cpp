#include "tables.hpp"

namespace steam_tables
{
extern "C" int findInValueMap23A(int key) noexcept
{
    const auto* row = lookup(valueMap23A, key);
    if (row)
        return row->value;
    return 0;
}
}
