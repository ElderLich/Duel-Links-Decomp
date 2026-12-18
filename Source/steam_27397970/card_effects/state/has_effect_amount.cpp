#include "state.hpp"

namespace steam_state
{
extern "C" int hasEffectAmount(Effect* effect, EffectInput*) noexcept
{
    return effectAmount(effect) != 0;
}
}
