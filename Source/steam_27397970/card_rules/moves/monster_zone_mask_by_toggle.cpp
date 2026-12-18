#include "moves.hpp"

namespace steam_moves
{
extern "C" int monsterZoneMaskByToggle(int player, int toggle, int parameter) noexcept
{
    int available;
    countOpenZones(player, 0, toggle ? -1 : 0, parameter, 0, 1, 0, &available);
    return available;
}
}
