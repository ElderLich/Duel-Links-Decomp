#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule11609(const SelectionRow* row, int player, int side) noexcept
{
    if (side != player)
        return;
    scanGraveyard(player, row->cardID, row->variant, nullptr,
                  nullptr, row->mask, 0);
}
}
