#include "tables.hpp"

namespace steam_tables
{
extern "C" int findPrimaryInValueMap311A(int key) noexcept
{
    const auto* row = lookup(valueMap311A, key);
    if (row)
        return row->primary;
    return 0;
}
}
