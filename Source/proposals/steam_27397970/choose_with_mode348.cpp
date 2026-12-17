#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int chooseWithMode348(Effect* effect, EffectInput* input) noexcept
{
    return chooseMode(effect, input, 348);
}
}
