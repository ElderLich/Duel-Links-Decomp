#include "duel_activation.h"

namespace steam_callbacks
{
using Effect = ActivationContext;
struct EffectInput;

// The caller interprets this code. Neither pointer is read by this entry.
extern "C" __declspec(dllexport) unsigned admissionCode(const Effect*, const EffectInput*) noexcept
{
    return 2u;
}
}

