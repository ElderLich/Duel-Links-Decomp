#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet27A(int key) noexcept
{
    return keySet27A[lowerBound(keySet27A, key)] == key;
}
}
