#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyHandRule11892(const SelectionRow* row, unsigned player, int slot) noexcept
{
    const auto* effect = effectState->activeEffect;
    if (!effect)
        return;
    const unsigned mask = row->mask | (static_cast<unsigned>(effect->choice) << 26);
    checkHandSlot(player, row->cardID, slot, 0, filterHandRule11885,
                  nullptr, mask, 0);
}
}
