#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOwnFlag4Set(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return (sourcePlayer(*effect).flags & 0x10) != 0;
    return 1;
}
}
