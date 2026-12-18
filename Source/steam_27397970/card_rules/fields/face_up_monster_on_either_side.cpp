#include "fields.hpp"

namespace steam_fields
{
extern "C" int faceUpMonsterOnEitherSide(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x14, 0, 0);
}
}
