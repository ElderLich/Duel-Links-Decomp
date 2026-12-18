#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule12223(const SelectionRow* row, int player, int side) noexcept
{
    if (side != player)
        return;
    scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule12223,
                  nullptr, row->mask, 0);
}
}
