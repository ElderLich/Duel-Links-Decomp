#include "moves.hpp"

namespace steam_moves
{
extern "C" int countFieldCardWithRule3(int player, int cardID, int parameter) noexcept
{
    return queryFieldCard(player, cardID, player, 18, -1, 3, parameter, 0);
}
}
