#include "zones.hpp"

namespace steam_zones
{
extern "C" int relaxedFaceUpMonster(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x814, 0, 0);
}
}
