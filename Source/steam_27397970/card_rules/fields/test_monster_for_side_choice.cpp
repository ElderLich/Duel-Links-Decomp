#include "fields.hpp"

namespace steam_fields
{
extern "C" int testMonsterForSideChoice(const Effect* effect, int player, int position) noexcept
{
    switch (effect->choice)
    {
    case 1:
        return testField(effect, player, position, 0x60011, 0, 0);
    case 2:
        return testField(effect, player, position, 0x20012, 0, 0);
    default:
        return 0;
    }
}
}
