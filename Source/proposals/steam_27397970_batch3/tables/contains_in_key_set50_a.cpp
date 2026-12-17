#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet50A(int key) noexcept
{
    return lookup(keySet50A, key) != nullptr;
}
}
