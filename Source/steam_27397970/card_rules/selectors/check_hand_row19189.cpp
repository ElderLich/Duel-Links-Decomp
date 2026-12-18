#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow19189(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow19189, nullptr, row->mask, 0);
}
}
