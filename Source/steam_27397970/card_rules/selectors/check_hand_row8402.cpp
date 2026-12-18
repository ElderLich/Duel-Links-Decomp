#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow8402(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow8402, nullptr, row->mask, 0x22);
}
}
