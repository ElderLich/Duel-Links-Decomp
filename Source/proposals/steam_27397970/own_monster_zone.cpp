#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int ownMonsterZone(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x4011, 0, 0);
}
}
