#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule12392(const SelectionRow* row, int player, unsigned packed) noexcept
{
    const int mode = packed >> 16 == static_cast<unsigned>(player) ? 4 : 0x20;
    int parameter = packed & 0xffff;
    return scanDeck(player, row->cardID, row->variant, filterDeckRow7618,
                    &parameter, row->mask, mode);
}
}
