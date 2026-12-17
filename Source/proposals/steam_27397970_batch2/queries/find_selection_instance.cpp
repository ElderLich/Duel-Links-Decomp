#include "queries.hpp"

namespace steam_queries
{
extern "C" int findSelectionInstance(unsigned player, unsigned key) noexcept
{
    return lookupSelectionInstance(player, key, 0);
}
}
