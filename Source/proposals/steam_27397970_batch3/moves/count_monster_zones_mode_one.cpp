#include "moves.hpp"

namespace steam_moves
{
extern "C" int countMonsterZonesModeOne(int player) noexcept
{
    return countOpenZones(player, 0, 0, 0, 0, 1, 0, nullptr);
}
}
