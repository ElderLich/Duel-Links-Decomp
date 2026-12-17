#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitEmptyHandOutsideHand(Effect* effect, EffectInput*) noexcept
{
    if (hasAdmissionException(effect))
        return 1;
    return gateContext->location != 13
        && sourcePlayer(*effect).handCount == 0;
}
}
