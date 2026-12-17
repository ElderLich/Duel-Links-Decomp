#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOnlyOpposingFieldZone(Effect* effect, EffectInput*) noexcept
{
    if (hasAdmissionException(effect))
        return 1;
    return otherPlayer(*effect).positions[12].cardID
        && !sourcePlayer(*effect).positions[12].cardID;
}
}
