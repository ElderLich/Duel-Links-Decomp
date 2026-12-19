#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitEmptyFieldZone(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return !sourcePlayer(*effect).positions[12].cardID;
    return 1;
}
}
