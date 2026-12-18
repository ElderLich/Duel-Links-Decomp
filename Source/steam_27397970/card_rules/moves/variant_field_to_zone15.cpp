#include "moves.hpp"

namespace steam_moves
{
extern "C" int variantFieldToZone15(int player, int cardID, int mode) noexcept
{
    return requestFieldDeparture(player, 0, cardID, 15, 0, 1, mode);
}
}
