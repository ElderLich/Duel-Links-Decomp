#include "fields.hpp"

namespace steam_fields
{
extern "C" int hasPositiveMonsterClass(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x814, 0, 0)
        && classifyFieldMonster(player, position, 0) > 0;
}
}
