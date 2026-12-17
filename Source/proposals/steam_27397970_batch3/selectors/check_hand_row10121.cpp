#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow10121(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow10121, nullptr, row->mask, 0x20);
}
}
