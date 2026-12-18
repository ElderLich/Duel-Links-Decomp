#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int applyStoredFieldAction(Effect* effect) noexcept
{
    applyFieldAction(effect->player, effect->position, 0, 0, 1, 0);
    return 1;
}
}
