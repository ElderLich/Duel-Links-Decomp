#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitBothOwnHighFlagsClear(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || (sourcePlayer(*effect).flags & 0x300000) == 0;
}
}
