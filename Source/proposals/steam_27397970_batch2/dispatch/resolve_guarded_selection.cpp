#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int resolveGuardedSelection(Effect* effect, EffectInput* input) noexcept
{
    // A resolver bound to this same entry must not call itself again.
    if (&resolveSelection == &resolveGuardedSelection)
        return 1;
    return resolveSelection(effect, input);
}
}
