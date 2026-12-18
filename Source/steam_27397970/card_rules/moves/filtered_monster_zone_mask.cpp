#include "moves.hpp"

namespace steam_moves
{
extern "C" int filteredMonsterZoneMask(int player, int parameter) noexcept
{
    int available;
    countOpenZones(player, 0, 0, parameter, 0, 0, 0x160000, &available);
    return available;
}
}
