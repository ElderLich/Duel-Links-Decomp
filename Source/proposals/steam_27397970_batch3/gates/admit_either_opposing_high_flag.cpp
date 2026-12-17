#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitEitherOpposingHighFlag(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || (otherPlayer(*effect).flags & 0x300000) != 0;
}
}
