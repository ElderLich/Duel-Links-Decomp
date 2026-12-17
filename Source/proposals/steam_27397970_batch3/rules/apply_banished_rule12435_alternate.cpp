#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyBanishedRule12435Alternate(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanBanished(player, row->cardID, row->variant, filterGraveyardRow3797,
                        &parameter, row->mask, 0x61);
}
}
