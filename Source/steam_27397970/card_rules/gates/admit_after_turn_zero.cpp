#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitAfterTurnZero(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || gateDuel->turnNumber != 0;
}
}
