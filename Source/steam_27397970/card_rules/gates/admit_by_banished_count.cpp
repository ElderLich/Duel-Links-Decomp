#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitByBanishedCount(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        const int count = sourcePlayer(*effect).banishedCount;
        if (effect->cardID != 5841)
        {
            if (effect->cardID == 16937)
                return count == 3;
        }
        else
            return count >= 7;
    }
    return 1;
}
}
