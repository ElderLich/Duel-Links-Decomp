#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitByGraveyardMinimum(Effect* effect, EffectInput*) noexcept
{
    if (hasAdmissionException(effect))
        return 1;
    unsigned minimum = 1;
    switch (effect->cardID)
    {
    case 3686:
    case 5360:
        minimum = 15;
        break;
    case 5852:
        minimum = 30;
        break;
    case 15011:
        minimum = 2;
        break;
    }
    return sourcePlayer(*effect).graveyardCount >= minimum;
}
}
