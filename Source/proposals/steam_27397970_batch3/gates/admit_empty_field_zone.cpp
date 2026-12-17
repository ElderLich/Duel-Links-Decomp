#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitEmptyFieldZone(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || !sourcePlayer(*effect).positions[12].cardID;
}
}
