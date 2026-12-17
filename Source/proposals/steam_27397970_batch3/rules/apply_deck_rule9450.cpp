#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule9450(const SelectionRow* row, int player, unsigned index) noexcept
{
    int parameter = static_cast<int>(~(1u << (index & 31)));
    return scanDeck(player, row->cardID, row->variant, matchesLevelMask,
                    &parameter, row->mask, 0x100);
}
}
