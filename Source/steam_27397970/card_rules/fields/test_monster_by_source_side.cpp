#include "fields.hpp"

namespace steam_fields
{
extern "C" int testMonsterBySourceSide(const Effect* effect, int player, int position) noexcept
{
    if (player == effect->player)
        return testSourceSideMonster(effect, player, position);
    return testField(effect, player, position, 0x800416, 0, 0);
}
}
