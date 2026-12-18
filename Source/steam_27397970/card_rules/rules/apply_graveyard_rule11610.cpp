#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule11610(const SelectionRow* row, int player, unsigned side) noexcept
{
    if (side != 1u - player)
        return;
    int parameter = player;
    scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule11610,
                  &parameter, row->mask, 0x1005);
}
}
