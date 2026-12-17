#include "moves.hpp"

namespace steam_moves
{
extern "C" int countBothSidesFromZone(int cardID, int reference, int zone) noexcept
{
    return queryFieldCard(-1, cardID, reference, zone, -1, 0, 0, 0);
}
}
