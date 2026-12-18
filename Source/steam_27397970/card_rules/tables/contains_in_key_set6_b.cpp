#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet6B(int key) noexcept
{
    return lookup(keySet6B, key) != nullptr;
}
}
