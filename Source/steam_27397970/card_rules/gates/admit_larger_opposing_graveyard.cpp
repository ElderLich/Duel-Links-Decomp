#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitLargerOpposingGraveyard(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return otherPlayer(*effect).graveyardCount > sourcePlayer(*effect).graveyardCount;
    return 1;
}
}
