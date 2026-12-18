#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule18954(const SelectionRow* row, int player, int) noexcept
{
    if (!effectState->activeEffect)
        return;
    scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule18954,
                  nullptr, row->mask, 0x2000);
}
}
