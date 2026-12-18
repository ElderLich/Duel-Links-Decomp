#include "moves.hpp"

namespace steam_moves
{
extern "C" int fieldToHandWhenReversed(int player, int cardID, int mode) noexcept
{
    if (!duelState->sideFlag)
        return 1;
    return requestFieldDeparture(player, 0, cardID, 13, 0, 0, mode);
}
}
