#include "fields.hpp"

namespace steam_fields
{
extern "C" int checkedOtherFaceDownBackRow(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x41448, 0, 0);
}
}
