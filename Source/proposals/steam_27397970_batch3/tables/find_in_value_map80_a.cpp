#include "tables.hpp"

namespace steam_tables
{
extern "C" int findInValueMap80A(int key) noexcept
{
    return readValue(valueMap80A, key);
}
}
