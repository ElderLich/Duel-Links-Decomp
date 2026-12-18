#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow9050(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         nullptr, nullptr, row->mask, 0x80);
}
}
