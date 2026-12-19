#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule11885(const SelectionRow* row, int player, int) noexcept
{
    unsigned mask = row->mask;
    const auto* effect = effectState->activeEffect;
    if (effect && effect->extra[0])
        mask &= ~0x6000u;
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule11885,
                         nullptr, mask, 0);
}
}
