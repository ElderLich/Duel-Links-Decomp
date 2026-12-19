#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOwnFlag30Clear(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return (sourcePlayer(*effect).flags & 0x40000000) == 0;
    return 1;
}
}
