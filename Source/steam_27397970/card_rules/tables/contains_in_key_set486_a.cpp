#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet486A(int key) noexcept
{
    return keySet486A[lowerBound(keySet486A, key)] == key;
}
}
