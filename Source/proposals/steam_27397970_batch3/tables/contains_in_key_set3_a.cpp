#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet3A(int key) noexcept
{
    return lookup(keySet3A, key) != nullptr;
}
}
