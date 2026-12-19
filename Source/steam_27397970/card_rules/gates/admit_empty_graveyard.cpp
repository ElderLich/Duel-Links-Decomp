#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitEmptyGraveyard(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return sourcePlayer(*effect).graveyardCount == 0;
    return 1;
}
}
