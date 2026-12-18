#include "search.hpp"

namespace steam_search
{
extern "C" int checkHandSlotMode32(const SelectionRow* row, unsigned player, int slot) noexcept
{
    int parameter = row->parameter;
    return checkHandSlot(player, row->cardID, slot, row->variant, row->predicate,
                         &parameter, row->mask, 32);
}
}
