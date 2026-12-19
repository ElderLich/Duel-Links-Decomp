#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesFaceDownMonsterOutsideSearch(const Effect* effect, int player, int position) noexcept
{
    return !testField(effect, player, position, 0x1118, 0, 0)
        ? 0
        : (searchMode(*effect) || testField(effect, player, position, 0x4040000, 0, 0));
}
}
