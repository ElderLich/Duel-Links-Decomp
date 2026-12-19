#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet38A(int key) noexcept
{
    return keySet38A[lowerBound(keySet38A, key)] == key;
}
}
