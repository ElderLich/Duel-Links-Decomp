#include "fields.hpp"

namespace steam_fields
{
extern "C" int checkedFaceDownOpposingCard(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x47a, 0, 0);
}
}
