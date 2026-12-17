#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int runDefaultChoice(Effect* effect, EffectInput* input) noexcept
{
    return chooseMode(effect, input, 0);
}
}
