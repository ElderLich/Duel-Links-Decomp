#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule13991(const SelectionRow* row, int player, unsigned packed) noexcept
{
    int parameter = packed & 0xffff;
    return scanDeck(player, row->cardID, -static_cast<int>(packed >> 16), matchesLevelMask,
                    &parameter, row->mask, 4);
}
}
