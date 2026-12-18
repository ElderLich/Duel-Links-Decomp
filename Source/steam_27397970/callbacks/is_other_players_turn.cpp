#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int isOtherPlayersTurn(Effect* effect) noexcept
{
    return duelState->turnPlayer != effect->player;
}
}
