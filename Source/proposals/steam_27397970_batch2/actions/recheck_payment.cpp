#include "actions.hpp"

namespace steam_actions
{
extern "C" int recheckPayment(Effect* effect, EffectInput* input) noexcept
{
    if (paymentState->stage == 0)
    {
        if (!recheckAction(effect, input))
            return -1;
        if (shouldStopPayment(effect))
        {
            stopPayment(effect);
            return -1;
        }
    }
    return continuePayment(effect, input);
}
}
