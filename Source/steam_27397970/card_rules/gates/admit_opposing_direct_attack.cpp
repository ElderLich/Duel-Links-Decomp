#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitOpposingDirectAttack(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || opposingDirectAttack(*effect);
}
}
