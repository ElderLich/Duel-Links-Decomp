#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitEitherPlayerFlag19(Effect* effect, EffectInput*) noexcept
{
    if (hasAdmissionException(effect))
        return 1;
    return (gateDuel->players[0].flags & 0x80000)
        || (gateDuel->players[1].flags & 0x80000);
}
}
