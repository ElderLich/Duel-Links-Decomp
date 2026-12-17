#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow19562(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow19562, nullptr, row->mask, 1);
}
}
