#include "state.hpp"

namespace steam_state
{
extern "C" int hasRoomForSpellTrap(Effect* effect, EffectInput* input) noexcept
{
    if (effect->position > 6)
        return checkOutsideMonsterZone(effect, input);
    return findSpellTrapZone(effect->player) >= 0;
}
}
