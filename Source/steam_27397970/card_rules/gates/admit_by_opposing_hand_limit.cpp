#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitByOpposingHandLimit(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        unsigned limit = 1;
        switch (effect->cardID)
        {
        case 16578:
        case 17888:
            limit = 0;
            break;
        case 17306:
            limit = 2;
            break;
        case 21518:
            limit = 4;
            break;
        }
        return otherPlayer(*effect).handCount <= limit;
    }
    return 1;
}
}
