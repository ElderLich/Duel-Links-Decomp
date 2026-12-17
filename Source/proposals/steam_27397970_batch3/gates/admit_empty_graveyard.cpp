#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitEmptyGraveyard(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || sourcePlayer(*effect).graveyardCount == 0;
}
}
