#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitMainOrBattlePhase(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        const unsigned phase = gateDuel->phase;
        if (phase != 2 && phase != 4)
            return phase == 3;
    }
    return 1;
}
}
