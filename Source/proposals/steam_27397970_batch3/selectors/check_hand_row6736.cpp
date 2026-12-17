#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow6736(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow6736, nullptr, row->mask, 2);
}
}
