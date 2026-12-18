#include "duel_activation.h"

namespace steam_callbacks
{
struct EffectInput;
}

namespace steam_actions
{
using Effect = ActivationContext;
using steam_callbacks::EffectInput;

extern "C" __declspec(dllexport) int matchesEventFour(const Effect* effect, const EffectInput*) noexcept
{
    return effect->event == 4;
}
}

