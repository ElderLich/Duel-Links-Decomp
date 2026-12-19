#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet1203A(int key) noexcept
{
    return keySet1203A[lowerBound(keySet1203A, key)] == key;
}
}
