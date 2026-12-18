#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int resolveForRecordedPlayer(Effect* effect) noexcept
{
    return resolveForPlayer(effect, effect->player);
}
}
