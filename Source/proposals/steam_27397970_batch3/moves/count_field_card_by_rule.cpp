#include "moves.hpp"

namespace steam_moves
{
extern "C" int countFieldCardByRule(int player, int cardID, int rule, int parameter) noexcept
{
    return queryFieldCard(player, cardID, player, 18, -1, rule, parameter, 0);
}
}
