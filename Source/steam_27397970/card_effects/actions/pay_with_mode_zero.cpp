#include "actions.hpp"

namespace steam_actions
{
extern "C" int payWithModeZero(Effect* effect, EffectInput* input) noexcept
{
    return processPayment(effect, input, 0);
}
}
