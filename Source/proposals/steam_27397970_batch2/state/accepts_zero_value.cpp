#include "state.hpp"

namespace steam_state
{
extern "C" int acceptsZeroValue(Effect* effect, EffectInput*) noexcept
{
    return checkPlayerValue(effect->player, 0) != 0;
}
}
