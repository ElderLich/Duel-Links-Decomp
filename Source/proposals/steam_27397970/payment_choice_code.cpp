#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int paymentChoiceCode(Effect* effect, EffectInput* input) noexcept
{
    return checkPayment(effect, input) ? 2 : 0;
}
}
