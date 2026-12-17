#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet200A(int key) noexcept
{
    return lookup(keySet200A, key) != nullptr;
}
}
