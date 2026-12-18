#include "moves.hpp"

namespace steam_moves
{
extern "C" int findFieldCardWithRule26(int player, int cardID, int position) noexcept
{
    return queryFieldCard(player, cardID, player, 18, excludedSlot(player, position), 26, 0, 1);
}
}
