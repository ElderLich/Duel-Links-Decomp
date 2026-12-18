#include "moves.hpp"

namespace steam_moves
{
extern "C" int opponentLacksCard11179(int player) noexcept
{
    const int opponent = 1 - player;
    return queryFieldCard(opponent, 11179, opponent, 18, -1, 0, 0, 0) == 0;
}
}
