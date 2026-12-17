#include "fields.hpp"

namespace steam_fields
{
extern "C" int otherFaceUpBackRow(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x41044, 0, 0);
}
}
