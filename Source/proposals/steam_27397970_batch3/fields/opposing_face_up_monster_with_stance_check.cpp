#include "fields.hpp"

namespace steam_fields
{
extern "C" int opposingFaceUpMonsterWithStanceCheck(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x80496, 0, 0);
}
}
