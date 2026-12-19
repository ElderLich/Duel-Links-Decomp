#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet261A(int key) noexcept
{
    const int low = lowerBound(keySet261A, key);
    if (keySet261A[low] == key)
        return 1;
    return 0;
}
}
