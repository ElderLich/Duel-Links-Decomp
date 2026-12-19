#include "fields.hpp"

namespace steam_fields
{
extern "C" int testBackRowBySelectionCount(const Effect* effect, int player, int position) noexcept
{
    const auto count = selectionCount(*effect);
    if (count < 2)
        return testField(effect, player, position, 0x41444, 0, 0);
    if (count < 5)
        return testField(effect, player, position, 0x41448, 0, 0);
    return testField(effect, player, position, 0x41440, 0, 0);
}
}
