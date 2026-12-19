#include "state.hpp"

namespace steam_state
{
extern "C" int isOwnStandbyPhase(Effect* effect, EffectInput*) noexcept
{
    if (duelStatus->turnPlayer == effect->player)
        return duelStatus->phase == 1;
    return 0;
}
}
