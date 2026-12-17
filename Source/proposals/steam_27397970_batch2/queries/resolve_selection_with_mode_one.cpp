#include "queries.hpp"

namespace steam_queries
{
extern "C" int resolveSelectionWithModeOne(Effect* effect, EffectInput* input) noexcept
{
    return resolveSelectionMode(effect, input, 1);
}
}
