#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule10699(const SelectionRow* row, int player, unsigned short value) noexcept
{
    const auto predicate = value ? filterDeckRule10699 : filterDeckRule10699Alternate;
    int parameter = value;
    return scanDeck(player, row->cardID, row->variant, predicate,
                    value ? &parameter : nullptr, row->mask, 4);
}
}
