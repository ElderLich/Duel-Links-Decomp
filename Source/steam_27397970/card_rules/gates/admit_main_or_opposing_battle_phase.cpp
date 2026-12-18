#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitMainOrOpposingBattlePhase(Effect* effect, EffectInput*) noexcept
{
    if (hasAdmissionException(effect))
        return 1;
    const auto phase = gateDuel->phase;
    return phase == 2 || phase == 4
        || (phase == 3 && gateDuel->turnPlayer == 1u - effect->player);
}
}
