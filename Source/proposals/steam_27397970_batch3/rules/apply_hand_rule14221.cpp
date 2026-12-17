#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyHandRule14221(const SelectionRow* row, unsigned player, int slot) noexcept
{
    const auto* effect = effectState->activeEffect;
    int parameter = effect ? effect->choice : 0;
    return checkHandSlot(player, row->cardID, slot, row->variant, filterDeckRow10953,
                         &parameter, row->mask, 2);
}
}
