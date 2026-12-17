#include "fields.hpp"

namespace steam_fields
{
extern "C" int opposingMonsterWithCombinedChecks(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x200412, 0, 0);
}
}
