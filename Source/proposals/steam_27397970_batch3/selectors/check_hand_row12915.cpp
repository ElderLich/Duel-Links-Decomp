#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow12915(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow12915, nullptr, row->mask, 0x80);
}
}
