#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyHandRule18813(const SelectionRow* row, unsigned player, int slot) noexcept
{
    const auto* effect = effectState->activeEffect;
    if (!effect)
        return;
    int parameter = instance(*effect);
    checkHandSlot(player, row->cardID, slot, row->variant, filterHandRule18813,
                  &parameter, row->mask, 0);
}
}
