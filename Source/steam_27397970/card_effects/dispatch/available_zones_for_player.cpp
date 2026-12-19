#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int availableZonesForPlayer(unsigned actingPlayer, unsigned fieldPlayer) noexcept
{
    constexpr unsigned oppositeSide = 0x200000u;
    const unsigned rules = actingPlayer != fieldPlayer ? oppositeSide : 0u;
    return monsterZoneCapacity(fieldPlayer, rules);
}
}
