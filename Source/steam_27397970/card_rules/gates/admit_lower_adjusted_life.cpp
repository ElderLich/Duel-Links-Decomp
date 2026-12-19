#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitLowerAdjustedLife(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        const unsigned key = *lifeMask & 0xffffu;
        const unsigned own = sourcePlayer(*effect).encodedLife ^ key;
        const unsigned other = otherPlayer(*effect).encodedLife ^ key;
        return static_cast<int>(own + gateContext->amount) < static_cast<int>(other);
    }
    return 1;
}
}
