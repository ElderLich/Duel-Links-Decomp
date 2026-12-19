#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOpposingDirectAttack(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        if (effect->event == 18 && !(effect->eventData & 0x2000)
            && gateBattle->player == 1 - effect->player)
            return gateBattle->direct != 0;
        return 0;
    }
    return 1;
}
}
