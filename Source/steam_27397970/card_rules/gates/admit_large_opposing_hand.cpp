#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitLargeOpposingHand(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        const unsigned minimum = effect->cardID != 6145 ? 5 : 8;
        return otherPlayer(*effect).handCount >= minimum;
    }
    return 1;
}
}
