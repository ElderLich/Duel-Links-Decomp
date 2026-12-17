#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow16301(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow16301, nullptr, row->mask, 1);
}
}
