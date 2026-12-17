#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule13534(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = static_cast<int>((static_cast<unsigned>(value) << 16) | static_cast<unsigned short>(row->parameter));
    return scanDeck(player, row->cardID, row->variant, filterDeckRule13534,
                    &parameter, row->mask, 0);
}
}
