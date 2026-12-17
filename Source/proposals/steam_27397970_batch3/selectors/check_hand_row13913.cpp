#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow13913(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow13913, nullptr, row->mask, 0);
}
}
