#include "tables.hpp"

namespace steam_tables
{
extern "C" int findSecondaryInValueMap311A(int key) noexcept
{
    return readExtended(valueMap311A, key, &ExtendedRow::secondary, 2);
}
}
