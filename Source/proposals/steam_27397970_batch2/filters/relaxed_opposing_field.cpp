#include "filters.hpp"

namespace steam_filters
{
extern "C" int relaxedOpposingField(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1872, 0, 0);
}
}
