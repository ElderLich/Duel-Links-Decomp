#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule11743(const SelectionRow* row, int player, int) noexcept
{
    int parameter = player;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule11743,
                         &parameter, row->mask, 0);
}
}
