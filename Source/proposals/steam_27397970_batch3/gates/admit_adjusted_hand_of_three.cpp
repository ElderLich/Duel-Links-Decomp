#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitAdjustedHandOfThree(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || adjustedHand(*effect) >= 3;
}
}
