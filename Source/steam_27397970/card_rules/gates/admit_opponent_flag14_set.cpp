#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOpponentFlag14Set(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return (otherPlayer(*effect).flags & 0x4000) != 0;
    return 1;
}
}
