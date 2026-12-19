#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitSecondMainByRules(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        const unsigned player = (effect->player ^ sideFlag(*effect)) & 1u;
        if (gateDuel->turnPlayer != player && effect->cardID != 13527 && effect->cardID != 22213)
            return 0;
        if (gateDuel->rules & 1)
            return effect->cardID == 8339 || effect->event == 24;
        return gateDuel->phase == 4;
    }
    return 1;
}
}
