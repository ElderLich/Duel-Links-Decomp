#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOwnFlag19Clear(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return (sourcePlayer(*effect).flags & 0x80000) == 0;
    return 1;
}
}
