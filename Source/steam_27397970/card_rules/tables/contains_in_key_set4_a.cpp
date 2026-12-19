#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet4A(int key) noexcept
{
    return keySet4A[lowerBound(keySet4A, key)] == key;
}
}
