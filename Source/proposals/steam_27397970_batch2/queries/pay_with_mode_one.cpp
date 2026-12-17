#include "queries.hpp"

namespace steam_queries
{
extern "C" int payWithModeOne(Effect* effect, EffectInput* input) noexcept
{
    return processPayment(effect, input, 1);
}
}
