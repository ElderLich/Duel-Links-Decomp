#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow6753(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow5837, nullptr, row->mask, 2);
}
}
