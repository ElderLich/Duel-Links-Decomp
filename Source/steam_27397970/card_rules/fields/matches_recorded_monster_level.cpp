#include "fields.hpp"

namespace steam_fields
{
static int sameLevel(const Effect* effect, int player, int position) noexcept
{
    int result = 0;
    if (recordedKey(*effect))
    {
        const int level = resolveMonsterLevel(nullptr, player, position, 0);
        if (level != recordedKey(*effect))
            return result;
        result = 1;
    }
    return result;
}

extern "C" int matchesRecordedMonsterLevel(const Effect* effect, int player, int position) noexcept
{
    const int eligible = testField(effect, player, position, 0x1814, 0, 0);
    if (!eligible)
        return eligible;
    return sameLevel(effect, player, position);
}
}
