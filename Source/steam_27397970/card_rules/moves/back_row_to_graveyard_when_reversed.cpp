#include "moves.hpp"

namespace steam_moves
{
extern "C" int backRowToGraveyardWhenReversed(int player, int cardID, int mode) noexcept
{
    if (!duelState->sideFlag)
        return 1;
    return requestFieldDeparture(player, 7, cardID, 16, 0, 0, mode);
}
}
