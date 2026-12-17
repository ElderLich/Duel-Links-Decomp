#include "moves.hpp"

namespace steam_moves
{
extern "C" int variantFieldWithFlag1024(int player, int cardID, int mode) noexcept
{
    return requestFieldDeparture(player, 0, cardID, 0, 1024, 1, mode);
}
}
