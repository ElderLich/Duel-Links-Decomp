#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule18511(const SelectionRow* row, int player, int parameter) noexcept
{
    if (!effectState->activeEffect)
        return;
    scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule18511,
                  &parameter, row->mask, 0x1000);
}
}
