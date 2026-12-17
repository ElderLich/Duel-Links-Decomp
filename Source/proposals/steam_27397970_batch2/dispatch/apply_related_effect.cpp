#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int applyRelatedEffect(Effect* effect, EffectInput* related) noexcept
{
    resolveAction(effect, related, 1);
    return 0;
}
}
