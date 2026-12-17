#include "fields.hpp"

namespace steam_fields
{
extern "C" int ownMonsterWithSearchCheck(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x2011, 0, 0);
}
}
