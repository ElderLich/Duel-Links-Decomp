#include "moves.hpp"

namespace steam_moves
{
extern "C" int countMonsterZonesBySelector(int player, int selector, int parameter) noexcept
{
    return countOpenZones(player, 0, selector, parameter, 0, 1, 0, nullptr);
}
}
