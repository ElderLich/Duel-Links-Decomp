#include "queries.hpp"

namespace steam_queries
{
extern "C" int countHandWithPropertyEight(unsigned player) noexcept
{
    return countHandByProperty(player, 8);
}
}
