#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule16226(const SelectionRow* row, int player, int) noexcept
{
    if (!effectState->activeEffect)
        return;
    scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule16226,
                  nullptr, row->mask, 0);
}
}
