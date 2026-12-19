#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitEmptyExtraMonsterZones(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        int occupied = 0;
        for (int i = 5; i <= 6; ++i)
        {
            if (sourcePlayer(*effect).positions[i].cardID
                && !(sourcePlayer(*effect).positions[i].status & 0x20))
                ++occupied;
        }
        return occupied == 0;
    }
    return 1;
}
}
