#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule10408(const SelectionRow* row, int player, unsigned side) noexcept
{
    if (side != 1u - player)
        return;
    scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow11203,
                  nullptr, row->mask, 0x1001);
}
}
