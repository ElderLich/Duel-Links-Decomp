#include "filters.hpp"

namespace steam_filters
{
extern "C" int checkHandWithPileRule(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant, sharedPileCandidate,
                         nullptr, row->mask, 0);
}
}
