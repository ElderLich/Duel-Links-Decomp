#include "fields.hpp"

namespace steam_fields
{
extern "C" int faceDownOpposingMonster(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1a, 0, 0);
}
}
