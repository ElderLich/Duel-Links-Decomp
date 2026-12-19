#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet261A(int key) noexcept
{
    return keySet261A[lowerBound(keySet261A, key)] == key;
}
}
