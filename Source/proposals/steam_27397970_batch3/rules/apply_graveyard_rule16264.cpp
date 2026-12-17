#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule16264(const SelectionRow* row, int player, int) noexcept
{
    const auto* effect = effectState->activeEffect;
    int parameter = effect ? effect->extra[1] : 0;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule16264,
                         &parameter, row->mask, 0);
}
}
