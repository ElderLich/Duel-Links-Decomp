#include "actions.hpp"

namespace steam_actions
{
extern "C" int resolveFixedDamage(Effect* effect) noexcept
{
    applyFixedDamage(effect);
    return 0;
}
}
