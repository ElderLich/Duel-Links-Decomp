#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet60A(int key) noexcept
{
    return lookup(keySet60A, key) != nullptr;
}
}
