#include "moves.hpp"

namespace steam_moves
{
extern "C" int requestFieldToZone15(int player, int cardID, int mode) noexcept
{
    return requestFieldDeparture(player, 0, cardID, 15, 0, 0, mode);
}
}
