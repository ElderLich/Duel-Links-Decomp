#include "moves.hpp"

namespace steam_moves
{
extern "C" int variantFlaggedLinkToGraveyard(int player, int cardID, int mode) noexcept
{
    return requestLinkedDeparture(player, 0, cardID, 16, 2, 1, mode);
}
}
