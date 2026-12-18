#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule10455Alternate(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->variant;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule10455Alternate,
                         &parameter, row->mask, 8);
}
}
