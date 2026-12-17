#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitValuedLink20593(Effect* effect, EffectInput*) noexcept
{
    if (hasAdmissionException(effect))
        return 1;
    const auto* link = findPlayerLink(gateDuel->players[0], 20593);
    return link && link->value >= 2;
}
}
