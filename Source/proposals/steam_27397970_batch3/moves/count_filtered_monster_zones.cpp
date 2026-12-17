#include "moves.hpp"

namespace steam_moves
{
extern "C" int countFilteredMonsterZones(int player) noexcept
{
    return countOpenZones(player, 0, 0, 0, 0, 0, 0x160000, nullptr);
}
}
