#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow9752(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow9752, nullptr, row->mask, 0x40);
}
}
