#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int runDefaultPayment(Effect* effect, EffectInput* input) noexcept
{
    return runPayment(effect, input, 0);
}
}
