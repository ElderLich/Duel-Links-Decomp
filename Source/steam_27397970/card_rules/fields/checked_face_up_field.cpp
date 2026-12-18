#include "fields.hpp"

namespace steam_fields
{
extern "C" int checkedFaceUpField(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1474, 0, 0);
}
}
