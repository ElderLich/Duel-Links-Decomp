#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitDuelFlag18(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return (gateDuel->flags & 0x40000) != 0;
    return 1;
}
}
