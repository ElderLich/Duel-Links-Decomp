#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet27A(int key) noexcept
{
    return lookup(keySet27A, key) != nullptr;
}
}
