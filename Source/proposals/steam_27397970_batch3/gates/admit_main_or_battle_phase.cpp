#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitMainOrBattlePhase(Effect* effect, EffectInput*) noexcept
{
    return hasAdmissionException(effect) || gateDuel->phase >= 2 && gateDuel->phase <= 4;
}
}
