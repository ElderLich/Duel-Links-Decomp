#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet44A(int key) noexcept
{
    return keySet44A[lowerBound(keySet44A, key)] == key;
}
}
