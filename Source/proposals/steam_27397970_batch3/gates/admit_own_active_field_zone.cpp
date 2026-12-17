#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOwnActiveFieldZone(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || activeFieldZone(sourcePlayer(*effect));
}
}
