#include "moves.hpp"

namespace steam_moves
{
extern "C" int variantFieldToHand(int player, int cardID, int mode) noexcept
{
    return requestFieldDeparture(player, 0, cardID, 13, 0, 1, mode);
}
}
