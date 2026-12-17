#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitLargeOpposingHand(Effect* effect, EffectInput*) noexcept
{
    if (hasAdmissionException(effect))
        return 1;
    const unsigned minimum = effect->cardID == 6145 ? 8 : 5;
    return otherPlayer(*effect).handCount >= minimum;
}
}
