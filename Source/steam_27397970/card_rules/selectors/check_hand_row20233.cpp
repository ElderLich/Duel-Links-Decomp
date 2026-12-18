#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow20233(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow20233, nullptr, row->mask, 0x80);
}
}
