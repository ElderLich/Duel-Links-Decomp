#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet12B(int key) noexcept
{
    return lookup(keySet12B, key) != nullptr;
}
}
