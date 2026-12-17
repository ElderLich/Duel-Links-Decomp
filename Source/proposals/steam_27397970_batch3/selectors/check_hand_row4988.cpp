#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow4988(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow4988, nullptr, row->mask, 0);
}
}
