#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitFirstMainPhase(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || gateDuel->phase == 2;
}
}
