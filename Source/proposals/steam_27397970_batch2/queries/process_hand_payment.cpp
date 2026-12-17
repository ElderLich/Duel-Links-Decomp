#include "queries.hpp"

namespace steam_queries
{
extern "C" int processHandPayment(Effect* effect, EffectInput* input) noexcept
{
    return handPaymentMode(effect, input, 0);
}
}
