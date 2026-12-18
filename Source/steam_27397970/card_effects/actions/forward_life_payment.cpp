#include "actions.hpp"

namespace steam_actions
{
extern "C" int forwardLifePayment(Effect* effect, EffectInput* input) noexcept
{
    if (&lifePayment == &forwardLifePayment)
        return 1;
    return lifePayment(effect, input);
}
}
