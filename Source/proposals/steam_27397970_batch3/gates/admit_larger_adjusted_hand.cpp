#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitLargerAdjustedHand(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || adjustedHand(*effect) > otherPlayer(*effect).handCount;
}
}
