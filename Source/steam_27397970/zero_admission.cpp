#include "duel_activation.h"

namespace steam_callbacks
{
struct EffectInput;
}

namespace steam_actions
{
using Effect = ActivationContext;
using steam_callbacks::EffectInput;

extern "C" __declspec(dllexport) int zeroAdmission(const Effect*, const EffectInput*) noexcept
{
    return 0;
}
}

