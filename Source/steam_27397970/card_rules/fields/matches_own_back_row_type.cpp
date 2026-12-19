#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesOwnBackRowType(const Effect* effect, int player, int position) noexcept
{
    if (testField(effect, player, position, 0x200441, 0, 0))
        return checkBackRowType(player, position) != 0;
    return 0;
}
}
