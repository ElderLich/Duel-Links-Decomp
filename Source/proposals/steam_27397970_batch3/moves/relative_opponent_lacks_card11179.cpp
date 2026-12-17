#include "moves.hpp"

namespace steam_moves
{
extern "C" int relativeOpponentLacksCard11179(const Effect* effect) noexcept
{
    const int opponent = 1 - ((effect->player ^ sideFlag(*effect)) & 1);
    return queryFieldCard(opponent, 11179, opponent, 18, -1, 0, 0, 0) == 0;
}
}
