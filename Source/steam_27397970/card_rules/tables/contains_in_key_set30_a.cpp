#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet30A(int key) noexcept
{
    return keySet30A[lowerBound(keySet30A, key)] == key;
}
}
