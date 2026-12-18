#include "moves.hpp"

namespace steam_moves
{
extern "C" int variantLinkBanish(int player, int cardID, int mode) noexcept
{
    return requestLinkedDeparture(player, 0, cardID, 17, 0, 1, mode);
}
}
