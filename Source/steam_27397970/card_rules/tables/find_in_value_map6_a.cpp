#include "tables.hpp"

namespace steam_tables
{
extern "C" int findInValueMap6A(int key) noexcept
{
    return readValue(valueMap6A, key);
}
}
