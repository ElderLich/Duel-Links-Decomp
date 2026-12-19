#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet12B(int key) noexcept
{
    return keySet12B[lowerBound(keySet12B, key)] == key;
}
}
