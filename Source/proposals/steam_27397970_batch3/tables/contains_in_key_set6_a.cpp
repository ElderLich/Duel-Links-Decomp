#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet6A(int key) noexcept
{
    return lookup(keySet6A, key) != nullptr;
}
}
