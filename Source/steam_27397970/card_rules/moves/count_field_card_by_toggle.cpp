#include "moves.hpp"

namespace steam_moves
{
extern "C" int countFieldCardByToggle(int player, int cardID, int toggle) noexcept
{
    return queryFieldCard(player, cardID, player, 18, -1, toggle ? 2 : 1, 0, 0);
}
}
