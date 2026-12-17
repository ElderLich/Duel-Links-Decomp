#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet28A(int key) noexcept
{
    return lookup(keySet28A, key) != nullptr;
}
}
