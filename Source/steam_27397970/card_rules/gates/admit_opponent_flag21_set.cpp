#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOpponentFlag21Set(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return (otherPlayer(*effect).flags & 0x200000) != 0;
    return 1;
}
}
