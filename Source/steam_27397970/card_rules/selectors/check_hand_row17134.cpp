#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow17134(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow17134, nullptr, row->mask, 0x20);
}
}
