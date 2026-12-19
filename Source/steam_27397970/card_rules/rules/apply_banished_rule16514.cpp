#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyBanishedRule16514(const SelectionRow* row, int player, unsigned short value) noexcept
{
    unsigned limit = 12;
    const int count = value;
    if (count)
        limit = static_cast<unsigned>(count) < 12 ? count : 12;
    const unsigned mask = row->mask | ((limit | 0x20u) << 17);
    return scanBanished(player, row->cardID, row->variant, filterBanishedRule16514,
                        nullptr, mask, 0x44);
}
}
