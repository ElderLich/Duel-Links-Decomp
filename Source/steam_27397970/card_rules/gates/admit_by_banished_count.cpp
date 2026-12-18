#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitByBanishedCount(Effect* effect, EffectInput*) noexcept
{
    if (hasAdmissionException(effect))
        return 1;
    const int count = sourcePlayer(*effect).banishedCount;
    if (effect->cardID == 5841)
        return count >= 7;
    if (effect->cardID == 16937)
        return count == 3;
    return 1;
}
}
