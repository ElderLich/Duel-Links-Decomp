#include "filters.hpp"

namespace steam_filters
{
extern "C" int checkHandByInstance(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant, handInstanceCandidate,
                         nullptr, row->mask, 2);
}
}
