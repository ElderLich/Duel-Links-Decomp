#include "moves.hpp"

namespace steam_moves
{
extern "C" int findFieldCardPosition(int player, int cardID) noexcept
{
    return queryFieldCard(player, cardID, player, 18, -1, 0, 0, 1);
}
}
