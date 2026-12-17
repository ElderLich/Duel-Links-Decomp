#include "moves.hpp"

namespace steam_moves
{
extern "C" int countFieldCardWithRule19(int player, int cardID) noexcept
{
    return queryFieldCard(player, cardID, player, 18, -1, 19, 0, 0);
}
}
