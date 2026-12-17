#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyHandRule19220(const SelectionRow* row, unsigned player, int slot) noexcept
{
    const auto* effect = effectState->activeEffect;
    if (!effect)
        return;
    int parameter = ~effect->extra[0] & 0x34;
    checkHandSlot(player, row->cardID, slot, row->variant, matchesPropertyMask,
                  &parameter, row->mask, 0x20);
}
}
