#include "moves.hpp"

namespace steam_moves
{
extern "C" int countFieldCardFromZone(int player, int cardID, int reference, int zone) noexcept
{
    return queryFieldCard(player, cardID, reference, zone, -1, 0, 0, 0);
}
}
