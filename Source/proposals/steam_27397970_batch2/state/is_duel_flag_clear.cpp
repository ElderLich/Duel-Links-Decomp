#include "state.hpp"

namespace steam_state
{
extern "C" int isDuelFlagClear(Effect*, EffectInput*) noexcept
{
    return (duelStatus->flags & 1u) == 0;
}
}
