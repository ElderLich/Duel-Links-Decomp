#include "filters.hpp"

namespace steam_filters
{
extern "C" int checkHandByCardRule(const SelectionRow* row, unsigned player, int slot) noexcept
{
    return checkHandSlot(player, row->cardID, slot, row->variant, handCardRuleCandidate,
                         nullptr, row->mask, 1);
}
}
