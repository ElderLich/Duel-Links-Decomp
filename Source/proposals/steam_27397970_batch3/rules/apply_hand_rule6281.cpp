#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyHandRule6281(const SelectionRow* row, unsigned player, int slot) noexcept
{
    const auto* effect = effectState->activeEffect;
    const unsigned limit = effect->choice;
    if (!limit || limit > 12)
        return;
    const unsigned mask = row->mask | (static_cast<unsigned>(limit) << 17);
    checkHandSlot(player, row->cardID, slot, row->variant, nullptr,
                  nullptr, mask, 2);
}
}
