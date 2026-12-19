#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet486A(int key) noexcept
{
    const int low = lowerBound(keySet486A, key);
    if (keySet486A[low] == key)
        return 1;
    return 0;
}
}
