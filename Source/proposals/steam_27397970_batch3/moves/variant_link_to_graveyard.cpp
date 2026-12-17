#include "moves.hpp"

namespace steam_moves
{
extern "C" int variantLinkToGraveyard(int player, int cardID, int mode) noexcept
{
    return requestLinkedDeparture(player, 0, cardID, 16, 0, 1, mode);
}
}
