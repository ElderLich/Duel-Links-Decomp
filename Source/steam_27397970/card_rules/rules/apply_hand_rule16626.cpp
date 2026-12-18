#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyHandRule16626(const SelectionRow* row, unsigned player, int slot) noexcept
{
    const auto* effect = effectState->activeEffect;
    if (!effect || !effect->choice)
        return;
    const unsigned mask = row->mask | (static_cast<unsigned>(effect->choice) << 26);
    checkHandSlot(player, row->cardID, slot, row->variant, nullptr,
                  nullptr, mask, 2);
}
}
