#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule13490(const SelectionRow* row, int player, unsigned short value) noexcept
{
    if (!effectState->activeEffect)
        return;
    const int mode = value == 6 ? 8 : 0;
    scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule13490,
                  nullptr, row->mask, mode);
}
}
