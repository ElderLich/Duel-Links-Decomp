#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitAdjustedHandOfThree(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return adjustedHand(*effect) >= 3;
    return 1;
}
}
