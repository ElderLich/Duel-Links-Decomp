#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitMainOrOpposingBattlePhase(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
    {
        const auto phase = gateDuel->phase;
        if (phase != 2 && phase != 4)
        {
            if (gateDuel->turnPlayer == 1u - effect->player)
                return phase == 3;
            return 0;
        }
    }
    return 1;
}
}
