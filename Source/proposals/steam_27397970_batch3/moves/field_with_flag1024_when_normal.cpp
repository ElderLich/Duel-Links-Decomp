#include "moves.hpp"

namespace steam_moves
{
extern "C" int fieldWithFlag1024WhenNormal(int player, int cardID, int mode) noexcept
{
    if (duelState->sideFlag)
        return 1;
    return requestFieldDeparture(player, 0, cardID, 0, 1024, 0, mode);
}
}
