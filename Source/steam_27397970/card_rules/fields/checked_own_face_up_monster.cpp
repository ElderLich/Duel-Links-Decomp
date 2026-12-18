#include "fields.hpp"

namespace steam_fields
{
extern "C" int checkedOwnFaceUpMonster(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x415, 0, 0);
}
}
