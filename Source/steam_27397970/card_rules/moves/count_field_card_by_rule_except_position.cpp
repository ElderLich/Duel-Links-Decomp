#include "moves.hpp"

namespace steam_moves
{
extern "C" int countFieldCardByRuleExceptPosition(int player, int cardID, int position, int rule, int parameter) noexcept
{
    return queryFieldCard(player, cardID, player, 18, excludedSlot(player, position), rule, parameter, 0);
}
}
