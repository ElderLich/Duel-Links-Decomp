#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet12A(int key) noexcept
{
    return lookup(keySet12A, key) != nullptr;
}
}
