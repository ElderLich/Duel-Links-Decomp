#include "tables.hpp"

namespace steam_tables
{
extern "C" int containsInKeySet38A(int key) noexcept
{
    return lookup(keySet38A, key) != nullptr;
}
}
