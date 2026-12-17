#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule12622(const SelectionRow* row, int player, int) noexcept
{
    const unsigned mask = row->mask | 0x220000u;
    int parameter = static_cast<int>(row->mask);
    return scanDeck(player, row->cardID, row->variant, filterDeckRule12622,
                    &parameter, mask, 0x10);
}
}
