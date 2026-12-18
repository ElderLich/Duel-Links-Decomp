#include "state.hpp"

namespace steam_state
{
extern "C" int canMoveWithModeOne(Effect* effect, EffectInput*) noexcept
{
    return checkMove(effect, 1) != 0;
}
}
