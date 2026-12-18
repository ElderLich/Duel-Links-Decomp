#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesRecordedMonsterLevel(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1814, 0, 0)
        && recordedKey(*effect) != 0
        && resolveMonsterLevel(nullptr, player, position, 0) == recordedKey(*effect);
}
}
