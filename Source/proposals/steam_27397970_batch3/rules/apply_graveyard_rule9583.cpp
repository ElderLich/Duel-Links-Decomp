#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule9583(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->parameter;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule9583,
                         &parameter, row->mask, 0x1000);
}
}
