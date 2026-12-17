#include "filters.hpp"

namespace steam_filters
{
extern "C" int checkedFieldCard(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1470, 0, 0);
}
}
