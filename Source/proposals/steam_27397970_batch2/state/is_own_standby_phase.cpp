#include "state.hpp"

namespace steam_state
{
extern "C" int isOwnStandbyPhase(Effect* effect, EffectInput*) noexcept
{
    return duelStatus->turnPlayer == effect->player && duelStatus->phase == 1;
}
}
