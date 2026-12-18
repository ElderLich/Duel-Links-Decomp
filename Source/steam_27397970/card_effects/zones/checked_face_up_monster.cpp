#include "zones.hpp"

namespace steam_zones
{
extern "C" int checkedFaceUpMonster(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x414, 0, 0);
}
}
