#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitSmallOpposingHand(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return otherPlayer(*effect).handCount <= 3;
    return 1;
}
}
