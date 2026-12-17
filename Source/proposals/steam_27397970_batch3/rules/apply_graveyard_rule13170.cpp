#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule13170(const SelectionRow* row, int player, int parameter) noexcept
{
    if (!effectState->activeEffect)
        return;
    scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule13170,
                  &parameter, row->mask, 0xc);
}
}
