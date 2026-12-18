#include "moves.hpp"

namespace steam_moves
{
extern "C" int countMonsterZonesWithParameter(int player, int parameter) noexcept
{
    return countOpenZones(player, 0, 0, parameter, 0, 0, 0, nullptr);
}
}
