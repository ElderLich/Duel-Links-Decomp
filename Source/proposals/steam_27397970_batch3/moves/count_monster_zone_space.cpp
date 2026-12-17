#include "moves.hpp"

namespace steam_moves
{
extern "C" int countMonsterZoneSpace(int player) noexcept
{
    return countOpenZones(player, 0, 0, 0, 0, 0, 0, nullptr);
}
}
