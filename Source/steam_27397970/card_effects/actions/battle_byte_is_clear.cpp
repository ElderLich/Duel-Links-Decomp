#include "actions.hpp"

namespace steam_actions
{
extern "C" int battleByteIsClear(const Effect*, const EffectInput*) noexcept
{
    return battleState->gate == 0;
}
}
