#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesFaceUpBackRowOutsideSearch(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1470, 0, 0)
        && (searchMode(*effect) || testField(effect, player, position, 0x44, 0, 0));
}
}
