#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet5A(int key) noexcept
{
    return lookup(keySet5A, key) != nullptr;
}
}
