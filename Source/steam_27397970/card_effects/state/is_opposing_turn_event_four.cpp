#include "state.hpp"

namespace steam_state
{
extern "C" int isOpposingTurnEventFour(Effect* effect, EffectInput*) noexcept
{
    if (duelStatus->turnPlayer == 1u - effect->player)
        return effect->event == 4;
    return 0;
}
}
