#include "moves.hpp"

namespace steam_moves
{
extern "C" int requestLinkBanish(int player, int cardID, int mode) noexcept
{
    return requestLinkedDeparture(player, 0, cardID, 17, 0, 0, mode);
}
}
