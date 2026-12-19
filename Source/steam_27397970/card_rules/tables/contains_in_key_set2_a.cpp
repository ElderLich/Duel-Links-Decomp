#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet2A(int key) noexcept
{
    return keySet2A[lowerBound(keySet2A, key)] == key;
}
}
