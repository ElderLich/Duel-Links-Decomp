#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyExtraDeckRule13184(const SelectionRow* row, int player, int parameter) noexcept
{
    if (!parameter)
        return;
    scanExtraDeck(player, row->cardID, row->variant, matchesLevelMask,
                  &parameter, row->mask, 0x800);
}
}
