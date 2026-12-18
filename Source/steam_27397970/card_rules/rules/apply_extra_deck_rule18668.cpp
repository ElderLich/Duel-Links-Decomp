#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyExtraDeckRule18668(const SelectionRow* row, int player, int) noexcept
{
    if (!effectState->activeEffect)
        return;
    scanExtraDeck(player, row->cardID, row->variant, filterExtraDeckRule18668,
                  nullptr, row->mask, 0x40);
}
}
