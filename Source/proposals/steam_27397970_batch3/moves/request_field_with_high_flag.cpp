#include "moves.hpp"

namespace steam_moves
{
extern "C" int requestFieldWithHighFlag(int player, int cardID, int mode) noexcept
{
    return requestFieldDeparture(player, 0, cardID, 0, 0x2000000, 0, mode);
}
}
