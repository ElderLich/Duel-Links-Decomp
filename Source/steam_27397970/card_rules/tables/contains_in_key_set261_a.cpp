#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet261A(int key) noexcept
{
    return lookup(keySet261A, key) != nullptr;
}
}
