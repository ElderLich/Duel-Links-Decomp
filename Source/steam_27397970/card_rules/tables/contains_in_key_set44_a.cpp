#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet44A(int key) noexcept
{
    return lookup(keySet44A, key) != nullptr;
}
}
