#include "moves.hpp"

namespace steam_moves
{
extern "C" int countFieldCardWithValidLowWord(int player, int cardID) noexcept
{
    if (cardID <= 0 || static_cast<unsigned short>(cardID) < 3000)
        return 0;
    return queryFieldCard(player, cardID, player, 18, -1, 0, 0, 0);
}
}
