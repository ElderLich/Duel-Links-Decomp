#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule14023(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->parameter;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule14023,
                         &parameter, row->mask, 8);
}
}
