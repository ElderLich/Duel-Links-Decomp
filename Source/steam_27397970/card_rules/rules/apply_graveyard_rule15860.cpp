#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule15860(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->parameter;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule15860,
                         &parameter, row->mask, 8);
}
}
