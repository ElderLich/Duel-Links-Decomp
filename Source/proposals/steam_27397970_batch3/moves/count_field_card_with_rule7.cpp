#include "moves.hpp"

namespace steam_moves
{
extern "C" int countFieldCardWithRule7(int player, int cardID, int parameter) noexcept
{
    return queryFieldCard(player, cardID, player, 18, -1, 7, parameter, 0);
}
}
