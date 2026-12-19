#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet12A(int key) noexcept
{
    return keySet12A[lowerBound(keySet12A, key)] == key;
}
}
