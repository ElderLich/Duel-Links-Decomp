#include "state.hpp"

namespace steam_state
{
extern "C" int isRecordedPlayersTurn(Effect* effect, EffectInput*) noexcept
{
    return duelStatus->turnPlayer == effect->player;
}
}
