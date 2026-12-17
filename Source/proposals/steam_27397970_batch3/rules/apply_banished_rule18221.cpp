#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyBanishedRule18221(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanBanished(player, row->cardID, row->variant, filterBanishedRule18221,
                        &parameter, row->mask, 0x40);
}
}
