#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow18737(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow18737, nullptr, row->mask, 2);
}
}
