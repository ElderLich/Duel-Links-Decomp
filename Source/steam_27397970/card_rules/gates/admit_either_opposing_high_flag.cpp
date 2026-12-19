#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitEitherOpposingHighFlag(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return (otherPlayer(*effect).flags & 0x300000) != 0;
    return 1;
}
}
