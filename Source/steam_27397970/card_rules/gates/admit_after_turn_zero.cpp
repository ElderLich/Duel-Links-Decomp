#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitAfterTurnZero(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return gateDuel->turnNumber != 0;
    return 1;
}
}
