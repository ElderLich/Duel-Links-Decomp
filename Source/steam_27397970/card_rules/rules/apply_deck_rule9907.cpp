#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule9907(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->parameter;
    return scanDeck(player, row->cardID, row->variant, filterGraveyardRow11287,
                    &parameter, row->mask, 0);
}
}
