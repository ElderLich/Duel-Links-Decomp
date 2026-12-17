#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyDeckRule18494(const SelectionRow* row, int player, unsigned short fallback) noexcept
{
    const unsigned value = row->parameter > 0 ? row->parameter : fallback;
    const int mode = static_cast<int>(value << 25);
    return scanDeck(player, row->cardID, row->variant, deckPermissionRule,
                    nullptr, row->mask, mode);
}
}
