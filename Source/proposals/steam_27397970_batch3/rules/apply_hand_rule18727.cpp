#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyHandRule18727(const SelectionRow* row, unsigned player, int slot) noexcept
{
    const auto* effect = effectState->activeEffect;
    if (!effect)
        return;
    const unsigned mask = row->mask | (effect->eventData << 23);
    checkHandSlot(player, row->cardID, slot, row->variant, nullptr,
                  nullptr, mask, 0x20);
}
}
