#include "fields.hpp"

namespace steam_fields
{
extern "C" int opposingFaceUpMonsterWithStatus(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x800016, 0, 0);
}
}
