#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule12804(const SelectionRow* row, int player, int) noexcept
{
    int parameter = player;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule12804,
                         &parameter, row->mask, 8);
}
}
