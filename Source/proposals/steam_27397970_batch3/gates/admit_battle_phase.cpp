#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitBattlePhase(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || gateDuel->phase == 3;
}
}
