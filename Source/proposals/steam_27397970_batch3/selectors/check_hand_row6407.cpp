#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow6407(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow6407, nullptr, row->mask, 0);
}
}
