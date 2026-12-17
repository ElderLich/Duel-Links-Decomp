#include "actions.hpp"

namespace steam_actions
{
extern "C" int resolveWithModeZero(Effect* effect, EffectInput* input) noexcept
{
    return resolveMode(effect, input, 0);
}
}
