#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyExtraDeckRule15850(const SelectionRow* row, int player, unsigned value) noexcept
{
    int parameter = static_cast<int>(value & 0xfeu);
    if (!parameter)
        return;
    scanExtraDeck(player, row->cardID, row->variant, matchesPropertyMask,
                  &parameter, row->mask, 0);
}
}
