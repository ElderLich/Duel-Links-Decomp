#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyHandRule16626(const SelectionRow* row, unsigned player, int slot) noexcept
{
    const auto* effect = effectState->activeEffect;
    if (!effect)
        return;
    const unsigned choice = effect->choice;
    if (!choice)
        return;
    const unsigned mask = row->mask | (choice << 26);
    checkHandSlot(player, row->cardID, slot, row->variant, nullptr,
                  nullptr, mask, 2);
}
}
