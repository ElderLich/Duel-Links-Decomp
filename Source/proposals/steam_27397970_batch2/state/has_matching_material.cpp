#include "state.hpp"

namespace steam_state
{
extern "C" int hasMatchingMaterial(Effect* effect, EffectInput*) noexcept
{
    return findMaterial(effect->player, effect->position, matchesMaterialGroup) != 0;
}
}
