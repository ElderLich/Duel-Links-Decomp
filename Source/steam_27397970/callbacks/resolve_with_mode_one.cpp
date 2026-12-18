#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int resolveWithModeOne(Effect* effect, EffectInput* input) noexcept
{
    return resolveMode(effect, input, 1);
}
}
