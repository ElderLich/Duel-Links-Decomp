#include "filters.hpp"

namespace steam_filters
{
extern "C" int checkedOpposingFieldCard(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1472, 0, 0);
}
}
