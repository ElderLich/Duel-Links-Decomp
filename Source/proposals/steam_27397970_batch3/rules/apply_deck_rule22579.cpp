#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule22579(const SelectionRow* row, int player, unsigned packed) noexcept
{
    const int mode = static_cast<int>((packed >> 16) << 25);
    int parameter = packed & 0xffff;
    return scanDeck(player, row->cardID, row->variant, differentSelectionKey,
                    &parameter, row->mask, mode);
}
}
