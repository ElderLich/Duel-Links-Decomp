#include "tables.hpp"

namespace steam_tables
{
extern "C" int findInValueMap4C(int key) noexcept
{
    return readValue(valueMap4C, key);
}
}
