#include "fields.hpp"

namespace steam_fields
{
extern "C" int checkedOpposingFieldForSearch(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x2472, 0, 0);
}
}
