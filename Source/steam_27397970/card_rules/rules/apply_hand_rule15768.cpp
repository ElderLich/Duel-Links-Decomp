#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyHandRule15768(const SelectionRow* row, unsigned player, int slot) noexcept
{
    const auto* effect = effectState->activeEffect;
    if (!effect)
        return;
    int parameter = effect->choice;
    checkHandSlot(player, row->cardID, slot, row->variant, filterHandRule15768,
                  &parameter, row->mask, 2);
}
}
