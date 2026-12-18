#include "state.hpp"

namespace steam_state
{
extern "C" int isOpposingTurnEventFour(Effect* effect, EffectInput*) noexcept
{
    return duelStatus->turnPlayer == 1u - effect->player && effect->event == 4;
}
}
