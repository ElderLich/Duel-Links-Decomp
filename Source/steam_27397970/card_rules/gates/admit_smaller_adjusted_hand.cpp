#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitSmallerAdjustedHand(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return adjustedHand(*effect) < otherPlayer(*effect).handCount;
    return 1;
}
}
