#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet2A(int key) noexcept
{
    return lookup(keySet2A, key) != nullptr;
}
}
