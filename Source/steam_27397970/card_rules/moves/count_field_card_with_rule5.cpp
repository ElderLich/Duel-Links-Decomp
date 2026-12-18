#include "moves.hpp"

namespace steam_moves
{
extern "C" int countFieldCardWithRule5(int player, int cardID, int parameter) noexcept
{
    return queryFieldCard(player, cardID, player, 18, -1, 5, parameter, 0);
}
}
