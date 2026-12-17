#include "fields.hpp"

namespace steam_fields
{
extern "C" int faceDownOpposingBackRow(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x4a, 0, 0);
}
}
