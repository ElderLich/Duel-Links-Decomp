#include "state.hpp"

namespace steam_state
{
extern "C" int isStepOne(Effect*, EffectInput*) noexcept
{
    return duelStatus->step == 1;
}
}
