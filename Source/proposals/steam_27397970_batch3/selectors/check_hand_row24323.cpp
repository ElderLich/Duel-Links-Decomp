#include "selectors.hpp"

namespace steam_selectors
{
extern "C" int checkHandRow24323(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant,
                         filterHandRow24323, nullptr, row->mask, 0x40);
}
}
