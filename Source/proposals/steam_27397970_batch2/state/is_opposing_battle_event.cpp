#include "state.hpp"

namespace steam_state
{
extern "C" int isOpposingBattleEvent(Effect* effect, EffectInput*) noexcept
{
    if (effect->event != 18 || (effect->eventData & 0x2000u))
        return 0;
    return battleStatus->player == 1 - effect->player;
}
}
