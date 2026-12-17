#include "fields.hpp"

namespace steam_fields
{
extern "C" int standardCheckedFaceUpBackRow(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1444, 0, 0);
}
}
