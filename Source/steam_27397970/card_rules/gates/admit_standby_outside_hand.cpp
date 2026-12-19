#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitStandbyOutsideHand(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        if (gateDuel->phase == 1 && gateDuel->turnPlayer == effect->player && effect->event <= 6)
            return gateContext->location != 13;
        return 0;
    }
    return 1;
}
}
