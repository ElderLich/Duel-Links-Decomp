#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitLowerAdjustedLife(Effect* effect, EffectInput*) noexcept
{
    if (hasAdmissionException(effect))
        return 1;
    const unsigned key = *lifeMask;
    const unsigned own = sourcePlayer(*effect).encodedLife ^ key;
    const unsigned other = otherPlayer(*effect).encodedLife ^ key;
    return static_cast<int>(own + gateContext->amount) < static_cast<int>(other);
}
}
