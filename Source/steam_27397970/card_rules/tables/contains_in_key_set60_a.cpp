#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet60A(int key) noexcept
{
    return keySet60A[lowerBound(keySet60A, key)] == key;
}
}
