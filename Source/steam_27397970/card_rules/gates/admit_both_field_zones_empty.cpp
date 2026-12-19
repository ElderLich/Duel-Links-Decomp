#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitBothFieldZonesEmpty(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        if (!gateDuel->players[0].positions[12].cardID)
            return !gateDuel->players[1].positions[12].cardID;
        return 0;
    }
    return 1;
}
}
