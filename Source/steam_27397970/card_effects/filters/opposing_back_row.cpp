#include "filters.hpp"

namespace steam_filters
{
extern "C" int opposingBackRow(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1042, 0, 0);
}
}
