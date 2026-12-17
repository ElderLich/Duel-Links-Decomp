#include "moves.hpp"

namespace steam_moves
{
extern "C" int variantFieldWithHighFlag(int player, int cardID, int mode) noexcept
{
    return requestFieldDeparture(player, 0, cardID, 0, 0x2000000, 1, mode);
}
}
