#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitStandbyOutsideHand(Effect* effect, EffectInput*) noexcept
{
    if (hasAdmissionException(effect))
        return 1;
    return gateDuel->phase == 1 && gateDuel->turnPlayer == effect->player
        && effect->event <= 6 && gateContext->location != 13;
}
}
