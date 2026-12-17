#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet12C(int key) noexcept
{
    return lookup(keySet12C, key) != nullptr;
}
}
