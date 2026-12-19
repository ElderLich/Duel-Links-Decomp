#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet28A(int key) noexcept
{
    return keySet28A[lowerBound(keySet28A, key)] == key;
}
}
