#include "queries.hpp"

namespace steam_queries
{
extern "C" int runPaymentWithModeOne(Effect* effect, EffectInput* input) noexcept
{
    return runPayment(effect, input, 1);
}
}
