#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyHandRule13865(const SelectionRow* row, unsigned player, int slot) noexcept
{
    const auto* effect = effectState->activeEffect;
    int parameter = effect ? effect->unknown[14] : 0;
    return checkHandSlot(player, row->cardID, slot, row->variant, filterDeckRow7618,
                         &parameter, row->mask, 0x20);
}
}
