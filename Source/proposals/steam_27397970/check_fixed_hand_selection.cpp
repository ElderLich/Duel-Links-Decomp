#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int checkFixedHandSelection(const SelectionRow* row, unsigned player, int slot) noexcept
{
    // This mode forwards the signed parameter unchanged, even when it is -1.
    int parameter = row->parameter;
    return checkHandSlot(player, row->cardID, slot, row->variant, row->predicate,
                         &parameter, row->mask, 2);
}
}
