#include "tables.hpp"

namespace steam_tables
{
extern "C" int findSecondaryInValueMap178A(int key) noexcept
{
    return readExtended(valueMap178A, key, &ExtendedRow::secondary, 2);
}
}
