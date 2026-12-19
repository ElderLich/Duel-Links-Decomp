#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet62A(int key) noexcept
{
    return keySet62A[lowerBound(keySet62A, key)] == key;
}
}
