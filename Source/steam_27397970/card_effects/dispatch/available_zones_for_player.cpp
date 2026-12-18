#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int availableZonesForPlayer(unsigned actingPlayer, unsigned fieldPlayer) noexcept
{
    constexpr unsigned oppositeSide = 0x200000u;
    const unsigned rules = actingPlayer == fieldPlayer ? 0u : oppositeSide;
    return monsterZoneCapacity(fieldPlayer, rules);
}
}
