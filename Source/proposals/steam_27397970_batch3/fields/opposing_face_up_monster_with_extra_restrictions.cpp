#include "fields.hpp"

namespace steam_fields
{
extern "C" int opposingFaceUpMonsterWithExtraRestrictions(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x80416, 0, 0);
}
}
