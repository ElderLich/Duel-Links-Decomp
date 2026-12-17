#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow18311(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow18311, nullptr, row->mask, 0);
}
}
