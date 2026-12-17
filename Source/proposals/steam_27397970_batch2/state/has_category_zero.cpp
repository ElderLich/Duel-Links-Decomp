#include "state.hpp"

namespace steam_state
{
extern "C" int hasCategoryZero(Effect* effect, EffectInput*) noexcept
{
    return countByCategory(effect->player, 0) != 0;
}
}
