#include "moves.hpp"

namespace steam_moves
{
extern "C" int variantBackRowBanish(int player, int cardID, int mode) noexcept
{
    return requestFieldDeparture(player, 7, cardID, 17, 0, 1, mode);
}
}
