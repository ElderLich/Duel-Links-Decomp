#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet4A(int key) noexcept
{
    return lookup(keySet4A, key) != nullptr;
}
}
