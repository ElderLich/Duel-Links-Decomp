#include "state.hpp"

namespace steam_state
{
extern "C" int checkRelativeValue(Effect* effect, EffectInput*) noexcept
{
    const int value = relativeValue(effect);
    if (!value)
        return 0;
    const int player = (effect->player ^ sideFlag(*effect)) & 1;
    return checkPlayerValue(player, value);
}
}
