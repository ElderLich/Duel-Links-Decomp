#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyExtraDeckRule17469(const SelectionRow* row, int player, int) noexcept
{
    if (!effectState->activeEffect)
        return;
    scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule17469,
                  nullptr, row->mask, 0x400);
}
}
