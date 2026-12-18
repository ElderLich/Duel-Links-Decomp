#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyHandRule16477Alternate(const SelectionRow* row, unsigned player, int slot) noexcept
{
    const auto* effect = effectState->activeEffect;
    if (!effect)
        return;
    int parameter = effect->extra[0];
    checkHandSlot(player, row->cardID, slot, row->variant, filterHandRule16477Alternate,
                  &parameter, row->mask, 0);
}
}
