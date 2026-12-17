#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow14440(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow14440, nullptr, row->mask, 2);
}
}
