#include "moves.hpp"

namespace steam_moves
{
extern "C" int variantFlaggedBackRowToGraveyard(int player, int cardID, int mode) noexcept
{
    return requestFieldDeparture(player, 7, cardID, 16, 2, 1, mode);
}
}
