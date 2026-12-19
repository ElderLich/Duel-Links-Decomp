#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitByOpposingGraveyardMinimum(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        unsigned minimum = 1;
        switch (effect->cardID)
        {
        case 5360:
            minimum = 15;
            break;
        case 11024:
            minimum = 8;
            break;
        case 20557:
        case 20818:
        case 21218:
            minimum = 25;
            break;
        }
        return otherPlayer(*effect).graveyardCount >= minimum;
    }
    return 1;
}
}
