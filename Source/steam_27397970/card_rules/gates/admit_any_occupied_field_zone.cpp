#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitAnyOccupiedFieldZone(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect) && !gateDuel->players[0].positions[12].cardID)
        return gateDuel->players[1].positions[12].cardID != 0;
    return 1;
}
}
