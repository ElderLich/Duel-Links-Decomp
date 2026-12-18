#include "tables.hpp"

namespace steam_tables
{
extern "C" int findInValueMap53A(int key) noexcept
{
    return readValue(valueMap53A, key);
}
}
