#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule16427(const SelectionRow* row, int player, int) noexcept
{
    if (!effectState->activeEffect)
        return;
    scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule16427,
                  nullptr, row->mask, 0);
}
}
