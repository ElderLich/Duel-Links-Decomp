#include "fields.hpp"

namespace steam_fields
{
extern "C" int checkedFaceUpOpposingField(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1476, 0, 0);
}
}
