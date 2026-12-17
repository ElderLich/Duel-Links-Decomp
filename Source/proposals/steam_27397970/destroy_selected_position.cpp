#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int destroySelectedPosition(Effect* effect) noexcept
{
    requestSelectedDestruction(effect);
    return 0;
}
}
