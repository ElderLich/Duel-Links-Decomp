#include "state.hpp"

namespace steam_state
{
extern "C" int isEndPhase(Effect*, EffectInput*) noexcept
{
    return duelStatus->phase == 5;
}
}
