#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow7382(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow7382, nullptr, row->mask, 2);
}
}
