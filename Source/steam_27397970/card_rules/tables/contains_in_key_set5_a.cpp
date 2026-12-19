#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet5A(int key) noexcept
{
    return keySet5A[lowerBound(keySet5A, key)] == key;
}
}
