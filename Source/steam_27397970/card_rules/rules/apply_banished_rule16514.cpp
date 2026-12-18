#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyBanishedRule16514(const SelectionRow* row, int player, unsigned short value) noexcept
{
    const unsigned limit = value && value < 12 ? value : 12;
    const unsigned mask = row->mask | ((limit | 0x20u) << 17);
    return scanBanished(player, row->cardID, row->variant, filterBanishedRule16514,
                        nullptr, mask, 0x44);
}
}
