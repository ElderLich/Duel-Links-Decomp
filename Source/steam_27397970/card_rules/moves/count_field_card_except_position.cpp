#include "moves.hpp"

namespace steam_moves
{
extern "C" int countFieldCardExceptPosition(int player, int cardID, int position) noexcept
{
    return queryFieldCard(player, cardID, player, 18, excludedSlot(player, position), 0, 0, 0);
}
}
