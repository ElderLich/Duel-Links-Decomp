#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyExtraDeckRule11683(const SelectionRow* row, int player, int limit) noexcept
{
    if (!limit || limit > 12)
        return;
    const unsigned mask = row->mask | (static_cast<unsigned>(limit) << 17) | 0x800u;
    scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule11683,
                  nullptr, mask, 0x100);
}
}
