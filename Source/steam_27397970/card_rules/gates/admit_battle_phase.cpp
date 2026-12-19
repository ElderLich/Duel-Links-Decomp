#include "gates.hpp"

namespace steam_gates
{
extern "C" int admitBattlePhase(Effect* effect, EffectInput*) noexcept
{
    if (!hasAdmissionException(effect))
        return gateDuel->phase == 3;
    return 1;
}
}
