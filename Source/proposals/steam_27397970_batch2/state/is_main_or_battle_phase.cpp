#include "state.hpp"

namespace steam_state
{
extern "C" int isMainOrBattlePhase(Effect*, EffectInput*) noexcept
{
    const unsigned phase = duelStatus->phase;
    return phase >= 2 && phase <= 4;
}
}
