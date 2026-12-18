#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule12894(const SelectionRow* row, int player, int) noexcept
{
    if (!effectState->activeEffect)
        return;
    scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule12894,
                  nullptr, row->mask, 8);
}
}
