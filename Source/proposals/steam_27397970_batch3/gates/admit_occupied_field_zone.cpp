#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOccupiedFieldZone(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || sourcePlayer(*effect).positions[12].cardID != 0;
}
}
