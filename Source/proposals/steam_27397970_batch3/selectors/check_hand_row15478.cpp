#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow15478(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow15478, nullptr, row->mask, 1);
}
}
