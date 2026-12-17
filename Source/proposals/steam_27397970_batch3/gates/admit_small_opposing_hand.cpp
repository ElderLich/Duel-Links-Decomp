#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitSmallOpposingHand(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || otherPlayer(*effect).handCount <= 3;
}
}
