#include "state.hpp"

namespace steam_state
{
extern "C" int hasChoices(Effect* effect, EffectInput*) noexcept
{
    return choiceCount(effect) != 0;
}
}
