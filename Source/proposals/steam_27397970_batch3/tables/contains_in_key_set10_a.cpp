#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet10A(int key) noexcept
{
    return lookup(keySet10A, key) != nullptr;
}
}
