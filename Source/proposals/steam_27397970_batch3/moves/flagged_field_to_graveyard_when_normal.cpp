#include "moves.hpp"

namespace steam_moves
{
extern "C" int flaggedFieldToGraveyardWhenNormal(int player, int cardID, int mode) noexcept
{
    if (duelState->sideFlag)
        return 1;
    return requestFieldDeparture(player, 0, cardID, 16, 2, 0, mode);
}
}
