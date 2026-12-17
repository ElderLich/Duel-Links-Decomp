#include "queries.hpp"

namespace steam_queries
{
extern "C" int checkHandAccess(unsigned player, int cardID) noexcept
{
    constexpr int hand = 13;
    return checkZoneAccess(player, hand, cardID);
}
}
