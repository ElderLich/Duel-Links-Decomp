#include "tables.hpp"

namespace steam_tables
{
extern "C" int findInValueMap4A(int key) noexcept
{
    return readValue(valueMap4A, key);
}
}
