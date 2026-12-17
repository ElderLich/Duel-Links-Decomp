#include "moves.hpp"

namespace steam_moves
{
extern "C" int countMonsterZonesInMask(int source, int player, unsigned mask) noexcept
{
    return countOpenZones(player, 0, 0, 0, ~mask, 0, source == player ? 0 : 0x200000, nullptr);
}
}
