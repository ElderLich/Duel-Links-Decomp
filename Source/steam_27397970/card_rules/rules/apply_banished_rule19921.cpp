#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyBanishedRule19921(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanBanished(player, row->cardID, row->variant, filterBanishedRule19921,
                        &parameter, row->mask, 0x40);
}
}
