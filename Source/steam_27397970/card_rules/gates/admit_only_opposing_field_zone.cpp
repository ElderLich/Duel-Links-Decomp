#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOnlyOpposingFieldZone(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        if (otherPlayer(*effect).positions[12].cardID)
            return !sourcePlayer(*effect).positions[12].cardID;
        return 0;
    }
    return 1;
}
}
