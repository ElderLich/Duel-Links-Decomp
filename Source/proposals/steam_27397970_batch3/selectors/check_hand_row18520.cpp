#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow18520(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow18520, nullptr, row->mask, 2);
}
}
