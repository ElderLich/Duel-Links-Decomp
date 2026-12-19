#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet6B(int key) noexcept
{
    return keySet6B[lowerBound(keySet6B, key)] == key;
}
}
