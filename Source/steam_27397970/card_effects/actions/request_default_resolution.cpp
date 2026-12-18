#include "actions.hpp"

namespace steam_actions
{
extern "C" int requestDefaultResolution(Effect* effect, EffectInput* input) noexcept
{
    resolveAction(effect, input, 0);
    return 0;
}
}
