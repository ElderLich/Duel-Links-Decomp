#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyBanishedRule20290(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanBanished(player, row->cardID, row->variant, filterBanishedRule20290,
                        &parameter, row->mask, 0x40);
}
}
