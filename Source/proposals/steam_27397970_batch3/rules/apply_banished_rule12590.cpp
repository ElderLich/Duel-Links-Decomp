#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyBanishedRule12590(const SelectionRow* row, int player, int) noexcept
{
    int parameter = row->parameter;
    return scanBanished(player, row->cardID, row->variant, filterBanishedRule12590,
                        &parameter, row->mask, 0x44);
}
}
