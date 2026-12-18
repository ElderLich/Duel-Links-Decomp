#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet62A(int key) noexcept
{
    return lookup(keySet62A, key) != nullptr;
}
}
