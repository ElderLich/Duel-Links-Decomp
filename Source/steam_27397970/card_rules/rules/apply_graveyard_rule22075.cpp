#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule22075(const SelectionRow* row, int player, unsigned char value) noexcept
{
    if (!effectState->activeEffect)
        return;
    int parameter = value;
    scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule22075,
                  &parameter, row->mask, 4);
}
}
