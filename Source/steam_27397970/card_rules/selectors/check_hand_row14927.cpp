#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow14927(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow14927, nullptr, row->mask, 2);
}
}
