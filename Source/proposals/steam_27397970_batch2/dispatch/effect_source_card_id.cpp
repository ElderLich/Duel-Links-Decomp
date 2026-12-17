#include "dispatch.hpp"

namespace steam_dispatch
{
extern "C" int effectSourceCardID(Effect* effect) noexcept
{
    return queryEffectSource(effect, 0);
}
}
