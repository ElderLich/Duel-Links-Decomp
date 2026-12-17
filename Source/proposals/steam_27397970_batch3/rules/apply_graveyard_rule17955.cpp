#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule17955(const SelectionRow* row, int player, unsigned short value) noexcept
{
    if (!effectState->activeEffect)
        return;
    int parameter = value;
    scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule17955,
                  &parameter, row->mask, 0);
}
}
