#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyHandRule14641(const SelectionRow* row, unsigned player, int slot) noexcept
{
    const auto* effect = effectState->activeEffect;
    int parameter = effect ? effect->extra[0] : 0;
    return checkHandSlot(player, row->cardID, slot, row->variant, filterHandRule14641,
                         &parameter, row->mask, 1);
}
}
