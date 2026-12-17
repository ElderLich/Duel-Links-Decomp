#include "fields.hpp"

namespace steam_fields
{
extern "C" int faceUpMonsterWithSearchCheck(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x2414, 0, 0);
}
}
