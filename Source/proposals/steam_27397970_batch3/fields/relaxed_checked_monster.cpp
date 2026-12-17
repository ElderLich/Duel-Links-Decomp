#include "fields.hpp"

namespace steam_fields
{
extern "C" int relaxedCheckedMonster(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0xc10, 0, 0);
}
}
