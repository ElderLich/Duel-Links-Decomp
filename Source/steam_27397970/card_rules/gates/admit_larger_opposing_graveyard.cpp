#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitLargerOpposingGraveyard(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || otherPlayer(*effect).graveyardCount > sourcePlayer(*effect).graveyardCount;
}
}
