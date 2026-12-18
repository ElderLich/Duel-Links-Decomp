#include "moves.hpp"

namespace steam_moves
{
extern "C" int monsterZoneMaskModeOne(int player) noexcept
{
    int available;
    countOpenZones(player, 0, 0, 0, 0, 1, 0, &available);
    return available;
}
}
