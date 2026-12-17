#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule16109(const SelectionRow* row, int player, unsigned value) noexcept
{
    int parameter = static_cast<int>(value & 0x1ffeu);
    return scanExtraDeck(player, row->cardID, row->variant, matchesLevelMask,
                         &parameter, row->mask, 0);
}
}
