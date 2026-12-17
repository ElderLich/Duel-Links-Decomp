#include "fields.hpp"

namespace steam_fields
{
extern "C" int matchesOpposingFieldType(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x100472, 0, 0) != 0;
}
}
