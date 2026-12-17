#include "fields.hpp"

namespace steam_fields
{
extern "C" int opposingMonsterWithEligibilityCheck(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x412, 0, 0);
}
}
