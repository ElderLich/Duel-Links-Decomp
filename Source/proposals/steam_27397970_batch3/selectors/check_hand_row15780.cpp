#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow15780(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow15780, nullptr, row->mask, 0);
}
}
