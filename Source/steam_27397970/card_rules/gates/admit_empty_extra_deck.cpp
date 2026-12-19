#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitEmptyExtraDeck(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return sourcePlayer(*effect).extraDeckCount == 0;
    return 1;
}
}
