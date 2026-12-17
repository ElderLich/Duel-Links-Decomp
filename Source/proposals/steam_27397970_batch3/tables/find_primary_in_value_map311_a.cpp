#include "tables.hpp"

namespace steam_tables
{
extern "C" int findPrimaryInValueMap311A(int key) noexcept
{
    return readExtended(valueMap311A, key, &ExtendedRow::primary, 0);
}
}
