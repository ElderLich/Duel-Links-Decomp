#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule14286(const SelectionRow* row, int player, int parameter) noexcept
{
    if (parameter < 0 || ((parameter >> 8) & 0xff) > 6)
        return;
    scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule14286,
                  &parameter, row->mask, 8);
}
}
