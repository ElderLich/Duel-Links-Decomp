#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitEitherActiveFieldZone(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return activeFieldZone(gateDuel->players[0])
            || activeFieldZone(gateDuel->players[1]);
    return 1;
}
}
