#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow9667(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow9667, nullptr, row->mask, 2);
}
}
