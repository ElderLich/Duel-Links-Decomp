#include "tables.hpp"

namespace steam_tables
{
extern "C" int findInValueMap4B(int key) noexcept
{
    return readValue(valueMap4B, key);
}
}
