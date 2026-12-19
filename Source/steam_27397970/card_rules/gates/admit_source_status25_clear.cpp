#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitSourceStatus25Clear(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return (sourcePlayer(*effect).positions[effect->position].status & 0x2000000) == 0;
    return 1;
}
}
