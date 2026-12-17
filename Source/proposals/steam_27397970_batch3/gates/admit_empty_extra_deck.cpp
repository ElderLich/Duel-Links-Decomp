#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitEmptyExtraDeck(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || sourcePlayer(*effect).extraDeckCount == 0;
}
}
