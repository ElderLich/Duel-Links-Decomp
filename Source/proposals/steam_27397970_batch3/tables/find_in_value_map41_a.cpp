#include "tables.hpp"

namespace steam_tables
{
extern "C" int findInValueMap41A(int key) noexcept
{
    return readValue(valueMap41A, key);
}
}
