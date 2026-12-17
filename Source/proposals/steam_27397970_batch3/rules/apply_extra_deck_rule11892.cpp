#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyExtraDeckRule11892(const SelectionRow* row, int player, int) noexcept
{
    const auto* effect = effectState->activeEffect;
    unsigned mask = row->mask;
    if (effect && effect->extra[0])
        mask &= ~0x6000u;
    return scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule11892,
                         nullptr, mask, 0);
}
}
