#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet3A(int key) noexcept
{
    return keySet3A[lowerBound(keySet3A, key)] == key;
}
}
