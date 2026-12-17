#include "filters.hpp"

namespace steam_filters
{
extern "C" int otherFieldCard(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x41870, 0, 0);
}
}
