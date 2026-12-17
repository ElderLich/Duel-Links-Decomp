#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyHandRule16394(const SelectionRow* row, unsigned player, int slot) noexcept
{
    const auto* effect = effectState->activeEffect;
    if (!effect || !effect->choice)
        return;
    int parameter = effect->choice;
    checkHandSlot(player, row->cardID, slot, row->variant, filterDeckRow7618,
                  &parameter, row->mask, 2);
}
}
