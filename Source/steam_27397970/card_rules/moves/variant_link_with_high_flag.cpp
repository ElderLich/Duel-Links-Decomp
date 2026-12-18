#include "moves.hpp"

namespace steam_moves
{
extern "C" int variantLinkWithHighFlag(int player, int cardID, int mode) noexcept
{
    return requestLinkedDeparture(player, 0, cardID, 0, 0x2000000, 1, mode);
}
}
