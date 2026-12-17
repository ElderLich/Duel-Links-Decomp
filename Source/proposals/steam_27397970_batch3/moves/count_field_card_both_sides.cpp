#include "moves.hpp"

namespace steam_moves
{
extern "C" int countFieldCardBothSides(int cardID) noexcept
{
    return queryFieldCard(-1, cardID, 0, 18, -1, 0, 0, 0);
}
}
