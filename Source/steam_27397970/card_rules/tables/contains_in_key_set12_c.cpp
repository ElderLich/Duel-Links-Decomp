#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet12C(int key) noexcept
{
    return keySet12C[lowerBound(keySet12C, key)] == key;
}
}
