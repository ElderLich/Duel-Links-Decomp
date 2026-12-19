#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet38A(int key) noexcept
{
    const int low = lowerBound(keySet38A, key);
    if (keySet38A[low] == key)
        return 1;
    return 0;
}
}
