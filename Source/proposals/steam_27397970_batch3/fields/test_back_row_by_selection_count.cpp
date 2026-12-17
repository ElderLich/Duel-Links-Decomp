#include "fields.hpp"

namespace steam_fields
{
extern "C" int testBackRowBySelectionCount(const Effect* effect, int player, int position) noexcept
{
    const auto count = selectionCount(*effect);
    const unsigned mask = count < 2 ? 0x41444 : count < 5 ? 0x41448 : 0x41440;
    return testField(effect, player, position, mask, 0, 0);
}
}
