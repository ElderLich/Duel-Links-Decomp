#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule18494(const SelectionRow* row, int player, unsigned short fallback) noexcept
{
    const unsigned value = row->parameter <= 0
        ? static_cast<unsigned>(fallback) << 25
        : static_cast<unsigned>(row->parameter) << 25;
    const int mode = static_cast<int>(value);
    return scanDeck(player, row->cardID, row->variant, deckPermissionRule,
                    nullptr, row->mask, mode);
}
}
