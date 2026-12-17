#include "moves.hpp"

namespace steam_moves
{
extern "C" int countFieldCardFromZoneByRule(int player, int cardID, int reference, int zone, int rule, int parameter) noexcept
{
    return queryFieldCard(player, cardID, reference, zone, -1, rule, parameter, 0);
}
}
