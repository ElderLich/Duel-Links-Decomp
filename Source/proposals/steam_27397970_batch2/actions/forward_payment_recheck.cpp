#include "actions.hpp"

namespace steam_actions
{
extern "C" int forwardPaymentRecheck(Effect* effect, EffectInput* input) noexcept
{
    if (&recheckPayment == &forwardPaymentRecheck)
        return 1;
    return recheckPayment(effect, input);
}
}
