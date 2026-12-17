#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int countMatchingGraveyardCards(unsigned player, CardTest matches) noexcept
{
    return countGraveyardMatches(player, matches, -1);
}
}
