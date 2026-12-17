#include "fields.hpp"

namespace steam_fields
{
extern "C" int testMonsterWithAttachment8338(const Effect* effect, int player, int position) noexcept
{
    if (!testField(effect, player, position, 0x80491, 0, 0))
        return 0;
    return hasCardAttached(player, position, 8338);
}
}
