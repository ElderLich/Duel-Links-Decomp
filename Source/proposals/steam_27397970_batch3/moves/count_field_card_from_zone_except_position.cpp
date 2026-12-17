#include "moves.hpp"

namespace steam_moves
{
extern "C" int countFieldCardFromZoneExceptPosition(int player, int cardID, int reference, int zone, int position) noexcept
{
    return queryFieldCard(player, cardID, reference, zone, excludedSlot(player, position), 0, 0, 0);
}
}
