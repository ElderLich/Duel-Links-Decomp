#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow8222(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow8222, nullptr, row->mask, 1);
}
}
