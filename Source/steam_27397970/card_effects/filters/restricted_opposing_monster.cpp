#include "filters.hpp"

namespace steam_filters
{
extern "C" int restrictedOpposingMonster(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x20412, 0, 0);
}
}
