#include "moves.hpp"

namespace steam_moves
{
extern "C" int flaggedLinkToGraveyardWhenNormal(int player, int cardID, int mode) noexcept
{
    if (duelState->sideFlag)
        return 1;
    return requestLinkedDeparture(player, 0, cardID, 16, 2, 0, mode);
}
}
