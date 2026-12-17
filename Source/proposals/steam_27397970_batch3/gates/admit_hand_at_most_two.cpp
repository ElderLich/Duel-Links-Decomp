#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitHandAtMostTwo(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || sourcePlayer(*effect).handCount <= 2;
}
}
