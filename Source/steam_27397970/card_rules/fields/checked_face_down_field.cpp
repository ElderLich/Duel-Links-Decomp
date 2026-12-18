#include "fields.hpp"

namespace steam_fields
{
extern "C" int checkedFaceDownField(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1478, 0, 0);
}
}
