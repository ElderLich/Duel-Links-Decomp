#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitSourceStatus25Clear(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || (sourcePlayer(*effect).positions[effect->position].status & 0x2000000) == 0;
}
}
