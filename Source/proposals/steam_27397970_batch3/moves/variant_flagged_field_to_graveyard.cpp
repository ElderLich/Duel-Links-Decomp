#include "moves.hpp"

namespace steam_moves
{
extern "C" int variantFlaggedFieldToGraveyard(int player, int cardID, int mode) noexcept
{
    return requestFieldDeparture(player, 0, cardID, 16, 2, 1, mode);
}
}
