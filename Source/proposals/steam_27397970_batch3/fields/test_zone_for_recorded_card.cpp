#include "fields.hpp"

namespace steam_fields
{
extern "C" int testZoneForRecordedCard(const Effect* effect, int player, int position) noexcept
{
    switch (recordedKey(*effect))
    {
    case 5894:
        return testField(effect, player, position, 0x1410, 0, 0);
    case 5897:
        return testField(effect, player, position, 0x1440, 0, 0);
    default:
        return testDefaultFieldRule(effect, player, position);
    }
}
}
