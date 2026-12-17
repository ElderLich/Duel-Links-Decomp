#include "moves.hpp"

namespace steam_moves
{
extern "C" int requestBackRowToHand(int player, int cardID, int mode) noexcept
{
    return requestFieldDeparture(player, 7, cardID, 13, 0, 0, mode);
}
}
