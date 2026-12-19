#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitFirstMainPhase(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return gateDuel->phase == 2;
    return 1;
}
}
