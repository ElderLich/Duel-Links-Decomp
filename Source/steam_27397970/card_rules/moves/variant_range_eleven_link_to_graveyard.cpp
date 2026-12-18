#include "moves.hpp"

namespace steam_moves
{
extern "C" int variantRangeElevenLinkToGraveyard(int player, int cardID, int mode) noexcept
{
    return requestLinkedDeparture(player, 11, cardID, 16, 2, 1, mode);
}
}
