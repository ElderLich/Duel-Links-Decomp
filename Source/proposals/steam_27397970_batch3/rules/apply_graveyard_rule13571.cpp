#include "rules.hpp"

namespace steam_rules
{
extern "C" void applyGraveyardRule13571(const SelectionRow* row, int player, int parameter) noexcept
{
    if (parameter < 0 || ((parameter >> 8) & 0xff) > 6)
        return;
    scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule13571,
                  &parameter, row->mask, 8);
}
}
