#include "filters.hpp"

namespace steam_filters
{
extern "C" int checkedBackRow(const Effect* effect, int player, int position) noexcept
{
    return testField(effect, player, position, 0x1440, 0, 0);
}
}
