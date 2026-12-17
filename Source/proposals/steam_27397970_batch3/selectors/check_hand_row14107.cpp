#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow14107(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow14107, nullptr, row->mask, 0x40);
}
}
