#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int selectExtraDeckRow10277(const SelectionRow* row, int player, int) noexcept
{
    const unsigned mask = row->mask | 0x900u;
    return scanExtraDeck(player, row->cardID, row->variant,
                         filterExtraDeckRow10277, nullptr, mask, 0x2100);
}
}
