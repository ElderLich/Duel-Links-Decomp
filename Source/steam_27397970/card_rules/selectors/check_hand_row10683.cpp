#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow10683(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow10683, nullptr, row->mask, 0x40);
}
}
