#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet486A(int key) noexcept
{
    return lookup(keySet486A, key) != nullptr;
}
}
