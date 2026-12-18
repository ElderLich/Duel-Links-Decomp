#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyHandRule11885(const SelectionRow* row, unsigned player, int slot) noexcept
{
    const auto* effect = effectState->activeEffect;
    if (!effect)
        return;
    checkHandSlot(player, row->cardID, slot, effect->choice, filterHandRule11885,
                  nullptr, row->mask, 0);
}
}
