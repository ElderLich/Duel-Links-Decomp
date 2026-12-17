#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitAnyOccupiedFieldZone(Effect* effect, EffectInput*) noexcept
{
    if (hasAdmissionException(effect))
        return 1;
    return gateDuel->players[0].positions[12].cardID
        || gateDuel->players[1].positions[12].cardID;
}
}
