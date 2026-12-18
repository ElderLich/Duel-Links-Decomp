#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int countMatchingFieldMonsters(unsigned player, CardTest matches) noexcept
{
    return countFieldMatches(player, matches, -1, 1);
}
}
