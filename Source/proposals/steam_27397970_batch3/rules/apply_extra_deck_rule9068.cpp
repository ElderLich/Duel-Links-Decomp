#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyExtraDeckRule9068(const SelectionRow* row, int player, unsigned packed) noexcept
{
    const unsigned limit = packed >> 16;
    if (!limit || limit > 12)
        return;
    const unsigned mask = row->mask | (limit << 17);
    int parameter = packed & 0xffff;
    scanExtraDeck(player, row->cardID, row->variant, filterDeckRow7618,
                  &parameter, mask, 0);
}
}
