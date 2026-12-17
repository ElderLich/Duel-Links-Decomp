#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow15531(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow15531, nullptr, row->mask, 1);
}
}
