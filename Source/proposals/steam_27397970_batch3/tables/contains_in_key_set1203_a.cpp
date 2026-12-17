#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet1203A(int key) noexcept
{
    return lookup(keySet1203A, key) != nullptr;
}
}
