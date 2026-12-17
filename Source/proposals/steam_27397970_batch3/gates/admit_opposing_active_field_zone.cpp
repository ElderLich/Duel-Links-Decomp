#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOpposingActiveFieldZone(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || activeFieldZone(otherPlayer(*effect));
}
}
