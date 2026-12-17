#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet335A(int key) noexcept
{
    return lookup(keySet335A, key) != nullptr;
}
}
