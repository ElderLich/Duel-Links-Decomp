#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyBanishedRule12163(const SelectionRow* row, int player, int parameter) noexcept
{
    if (parameter <= 0)
        return;
    scanBanished(player, row->cardID, row->variant, filterBanishedRule12163,
                 &parameter, row->mask, 0x41);
}
}
