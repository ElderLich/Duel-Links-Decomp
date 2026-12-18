#include "moves.hpp"

namespace steam_moves
{
extern "C" int variantWholeFieldToGraveyard(int player, int cardID, int mode) noexcept
{
    return requestFieldDeparture(player, 12, cardID, 16, 2, 1, mode);
}
}
