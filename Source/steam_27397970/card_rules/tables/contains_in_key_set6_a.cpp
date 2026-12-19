#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet6A(int key) noexcept
{
    return keySet6A[lowerBound(keySet6A, key)] == key;
}
}
