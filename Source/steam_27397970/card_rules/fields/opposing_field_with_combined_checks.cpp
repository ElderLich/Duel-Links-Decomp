#include "fields.hpp"

namespace steam_fields
{
extern "C" int opposingFieldWithCombinedChecks(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x200472, 0, 0);
}
}
