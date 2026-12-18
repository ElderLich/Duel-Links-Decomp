#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule18532(const SelectionRow* row, int player, int parameter) noexcept
{
    if (!effectState->activeEffect)
        return;
    scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule18532,
                  &parameter, row->mask, 0);
}
}
