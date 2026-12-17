#include "moves.hpp"

namespace steam_moves
{
extern "C" int requestLinkToHand(int player, int cardID, int mode) noexcept
{
    return requestLinkedDeparture(player, 0, cardID, 13, 0, 0, mode);
}
}
