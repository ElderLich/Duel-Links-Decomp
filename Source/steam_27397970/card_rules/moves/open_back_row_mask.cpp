#include "moves.hpp"

namespace steam_moves
{
extern "C" int openBackRowMask(int player) noexcept
{
    int available;
    countOpenZones(player, 7, 0, 0, 0, 0, 0, &available);
    return available;
}
}
