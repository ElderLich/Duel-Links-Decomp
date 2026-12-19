#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitEitherPlayerFlag19(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect) && !(gateDuel->players[0].flags & 0x80000))
        return (gateDuel->players[1].flags & 0x80000) != 0;
    return 1;
}
}
