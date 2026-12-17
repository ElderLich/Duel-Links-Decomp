#include "moves.hpp"

namespace steam_moves
{
extern "C" int fieldToZone15WhenReversed(int player, int cardID, int mode) noexcept
{
    if (!duelState->sideFlag)
        return 1;
    return requestFieldDeparture(player, 0, cardID, 15, 0, 0, mode);
}
}
