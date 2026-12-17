#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyHandRule13853(const SelectionRow* row, unsigned player, int slot) noexcept
{
    const auto* effect = effectState->activeEffect;
    int parameter = effect ? instance(*effect) : 0;
    return checkHandSlot(player, row->cardID, slot, row->variant, differentSelectionKey,
                         &parameter, row->mask, 0x40);
}
}
