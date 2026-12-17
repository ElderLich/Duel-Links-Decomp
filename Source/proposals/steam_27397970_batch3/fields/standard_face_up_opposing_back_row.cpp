#include "fields.hpp"

namespace steam_fields
{
extern "C" int standardFaceUpOpposingBackRow(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1046, 0, 0);
}
}
