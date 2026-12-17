#include "fields.hpp"

namespace steam_fields
{
extern "C" int opposingMonsterWithTypeChecks(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x100412, 0, 0);
}
}
