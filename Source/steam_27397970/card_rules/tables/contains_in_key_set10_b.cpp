#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet10B(int key) noexcept
{
    return keySet10B[lowerBound(keySet10B, key)] == key;
}
}
