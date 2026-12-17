#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule7107(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->parameter > 0 ? row->parameter : row->cardID;
    return scanDeck(player, row->cardID, row->variant, filterDeckRule7107,
                    &parameter, row->mask, 0);
}
}
