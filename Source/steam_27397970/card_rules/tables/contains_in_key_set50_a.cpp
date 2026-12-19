#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet50A(int key) noexcept
{
    return keySet50A[lowerBound(keySet50A, key)] == key;
}
}
