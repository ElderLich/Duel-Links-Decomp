#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet43A(int key) noexcept
{
    return lookup(keySet43A, key) != nullptr;
}
}
