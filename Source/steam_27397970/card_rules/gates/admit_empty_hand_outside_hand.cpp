#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitEmptyHandOutsideHand(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        if (gateContext->location != 13)
            return sourcePlayer(*effect).handCount == 0;
        return 0;
    }
    return 1;
}
}
