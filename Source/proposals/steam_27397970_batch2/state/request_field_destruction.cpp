#include "state.hpp"

namespace steam_state
{
extern "C" int requestFieldDestruction(Effect* effect, EffectInput*) noexcept
{
    queueFieldAction(effect, 16, 2);
    return 0;
}
}
