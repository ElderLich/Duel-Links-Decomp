#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOccupiedFieldZone(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return sourcePlayer(*effect).positions[12].cardID != 0;
    return 1;
}
}
