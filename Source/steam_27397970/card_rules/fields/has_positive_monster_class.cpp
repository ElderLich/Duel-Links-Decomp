#include "fields.hpp"

namespace steam_fields
{
extern "C" int hasPositiveMonsterClass(const Effect* effect, int player, int position) noexcept
{
    if (testField(effect, player, position, 0x814, 0, 0))
        return classifyFieldMonster(player, position, 0) > 0;
    return 0;
}
}
