#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule20784(const SelectionRow* row, int player, unsigned short value) noexcept
{
    if (!effectState->activeEffect)
        return;
    int parameter = value;
    scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule20784,
                  &parameter, row->mask, 0);
}
}
