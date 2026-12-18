#include "fields.hpp"

namespace steam_fields
{
extern "C" int standardFaceDownOpposingBackRow(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x104a, 0, 0);
}
}
