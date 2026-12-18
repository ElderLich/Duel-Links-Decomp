#include "fields.hpp"

namespace steam_fields
{
extern "C" int relaxedFaceUpOpponentWithTypeCheck(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x100816, 0, 0);
}
}
