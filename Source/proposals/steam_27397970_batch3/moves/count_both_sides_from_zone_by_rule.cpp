#include "moves.hpp"

namespace steam_moves
{
extern "C" int countBothSidesFromZoneByRule(int cardID, int reference, int zone, int rule, int parameter) noexcept
{
    return queryFieldCard(-1, cardID, reference, zone, -1, rule, parameter, 0);
}
}
