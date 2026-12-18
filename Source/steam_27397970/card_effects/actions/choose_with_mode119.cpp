#include "actions.hpp"

namespace steam_actions
{
extern "C" int chooseWithMode119(Effect* effect, EffectInput* input) noexcept
{
    return chooseMode(effect, input, 119);
}
}
