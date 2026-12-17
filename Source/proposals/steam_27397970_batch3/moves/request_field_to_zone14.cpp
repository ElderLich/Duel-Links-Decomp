#include "moves.hpp"

namespace steam_moves
{
extern "C" int requestFieldToZone14(int player, int cardID, int mode) noexcept
{
    return requestFieldDeparture(player, 0, cardID, 14, 0, 0, mode);
}
}
