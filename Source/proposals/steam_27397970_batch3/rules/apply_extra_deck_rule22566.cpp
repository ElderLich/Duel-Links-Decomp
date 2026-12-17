#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyExtraDeckRule22566(const SelectionRow* row, int player, int parameter) noexcept
{
    if (!parameter)
        return;
    scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule22566,
                  &parameter, row->mask, 0);
}
}
