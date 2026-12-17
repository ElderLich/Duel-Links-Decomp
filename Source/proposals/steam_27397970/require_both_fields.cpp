#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int requireBothFields(const Effect* effect, const EffectInput*) noexcept
{
    if (!hasFieldChoice(effect, 1 - effect->player))
        return 0;
    return hasFieldChoice(effect, effect->player) ? 2 : 0;
}
}
