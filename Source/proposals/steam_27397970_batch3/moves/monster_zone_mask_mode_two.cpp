#include "moves.hpp"

namespace steam_moves
{
extern "C" int monsterZoneMaskModeTwo(int player, int parameter) noexcept
{
    int available;
    countOpenZones(player, 0, 0, parameter, 0, 2, 0, &available);
    return available;
}
}
