#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule16221(const SelectionRow* row, int player, unsigned value) noexcept
{
    int parameter = static_cast<int>(value & ~0x10000000u);
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule16221,
                         &parameter, row->mask, 0);
}
}
