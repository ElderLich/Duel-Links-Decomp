#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitFirstPlayerLink16882(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        const bool present = findPlayerLink(gateDuel->players[0], 16882) != nullptr;
        if (!present)
            return 0;
    }
    return 1;
}
}
