#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyExtraDeckRule11437(const SelectionRow* row, int player, int parameter) noexcept
{
    if (!parameter)
        return;
    scanExtraDeck(player, row->cardID, row->variant, filterGraveyardRule18201,
                  &parameter, row->mask, 2);
}
}
