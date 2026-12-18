#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule7555(const SelectionRow* row, int player, int) noexcept
{
    if (!effectState->activeEffect)
        return;
    scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule7555,
                  nullptr, row->mask, 0x1000);
}
}
