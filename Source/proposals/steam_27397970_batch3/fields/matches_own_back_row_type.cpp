#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesOwnBackRowType(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x200441, 0, 0)
        && checkBackRowType(player, position);
}
}
