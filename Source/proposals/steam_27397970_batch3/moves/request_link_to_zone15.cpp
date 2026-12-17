#include "moves.hpp"

namespace steam_moves
{
extern "C" int requestLinkToZone15(int player, int cardID, int mode) noexcept
{
    return requestLinkedDeparture(player, 0, cardID, 15, 0, 0, mode);
}
}
