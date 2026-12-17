#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow10948(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow10948, nullptr, row->mask, 0);
}
}
