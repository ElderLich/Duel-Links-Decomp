#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow8504(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow8504, nullptr, row->mask, 0x22);
}
}
