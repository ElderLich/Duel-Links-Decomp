#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOpposingActiveFieldZone(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return activeFieldZone(otherPlayer(*effect));
    return 1;
}
}
