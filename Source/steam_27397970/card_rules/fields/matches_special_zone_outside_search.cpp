#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesSpecialZoneOutsideSearch(const Effect* effect, int player, int position) noexcept
{
    auto eligible = [effect, player, position]() noexcept {
        return testField(effect, player, position, 0x100470, 0, 0)
            && (searchMode(*effect) || testField(effect, player, position, 0x60, 0, 0));
    };
    if (eligible())
        return 1;
    return 0;
}
}
