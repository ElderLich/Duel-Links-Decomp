#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet10B(int key) noexcept
{
    return lookup(keySet10B, key) != nullptr;
}
}
