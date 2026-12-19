#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet43A(int key) noexcept
{
    return keySet43A[lowerBound(keySet43A, key)] == key;
}
}
