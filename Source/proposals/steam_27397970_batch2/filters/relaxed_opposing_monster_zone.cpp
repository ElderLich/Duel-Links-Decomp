#include "filters.hpp"

namespace steam_filters
{
extern "C" int relaxedOpposingMonsterZone(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1812, 0, 0);
}
}
