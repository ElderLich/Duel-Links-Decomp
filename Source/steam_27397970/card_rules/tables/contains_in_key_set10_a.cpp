#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet10A(int key) noexcept
{
    return keySet10A[lowerBound(keySet10A, key)] == key;
}
}
