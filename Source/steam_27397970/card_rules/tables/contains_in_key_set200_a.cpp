#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet200A(int key) noexcept
{
    return keySet200A[lowerBound(keySet200A, key)] == key;
}
}
