#include "filters.hpp"

namespace steam_filters
{
extern "C" int relaxedOwnField(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1871, 0, 0);
}
}
