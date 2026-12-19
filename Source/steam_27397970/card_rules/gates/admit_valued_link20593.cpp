#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitValuedLink20593(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        const auto* link = findPlayerLink(gateDuel->players[0], 20593);
        if (!link)
            return 0;
        return link->value >= 2;
    }
    return 1;
}
}
