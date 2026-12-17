#include "fields.hpp"

namespace steam_fields
{
extern "C" int opposingMonsterWithOverlayCheck(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1000812, 0, 0);
}
}
