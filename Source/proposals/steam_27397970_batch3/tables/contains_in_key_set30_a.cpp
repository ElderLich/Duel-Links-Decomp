#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet30A(int key) noexcept
{
    return lookup(keySet30A, key) != nullptr;
}
}
