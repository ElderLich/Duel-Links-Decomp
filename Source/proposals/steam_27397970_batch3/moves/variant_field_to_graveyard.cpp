#include "moves.hpp"

namespace steam_moves
{
extern "C" int variantFieldToGraveyard(int player, int cardID, int mode) noexcept
{
    return requestFieldDeparture(player, 0, cardID, 16, 0, 1, mode);
}
}
