#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int availableMonsterZones(unsigned player) noexcept
{
    return monsterZoneCapacity(player, 0);
}
}
