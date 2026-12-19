#include "state.hpp"

namespace steam_state
{
extern "C" int hasRoomForSpellTrap(Effect* effect, EffectInput* input) noexcept
{
    if (effect->position <= 6)
    {
        if (findSpellTrapZone(effect->player) < 0)
            return 0;
        return 1;
    }
    return checkOutsideMonsterZone(effect, input);
}
}
