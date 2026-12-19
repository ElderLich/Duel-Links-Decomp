#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitBothOwnHighFlagsClear(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        const unsigned flags = sourcePlayer(*effect).flags;
        if (!(flags & 0x100000))
            return !(flags & 0x200000);
        return 0;
    }
    return 1;
}
}
