#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet335A(int key) noexcept
{
    return keySet335A[lowerBound(keySet335A, key)] == key;
}
}
