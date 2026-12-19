#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitHandAtMostTwo(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return sourcePlayer(*effect).handCount <= 2;
    return 1;
}
}
