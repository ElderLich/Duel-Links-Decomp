#include "fields.hpp"

namespace steam_fields
{
extern "C" int relaxedCheckedOpposingMonster(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0xc12, 0, 0);
}
}
