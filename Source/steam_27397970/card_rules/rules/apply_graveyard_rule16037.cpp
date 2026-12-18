#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule16037(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = static_cast<int>((static_cast<unsigned>(row->parameter) << 16) | value);
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule16037,
                         &parameter, row->mask, 8);
}
}
