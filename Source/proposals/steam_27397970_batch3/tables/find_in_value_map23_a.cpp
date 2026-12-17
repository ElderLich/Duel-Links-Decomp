#include "tables.hpp"

namespace steam_tables
{
extern "C" int findInValueMap23A(int key) noexcept
{
    return readValue(valueMap23A, key);
}
}
