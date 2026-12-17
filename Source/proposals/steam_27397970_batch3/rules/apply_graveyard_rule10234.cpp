#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule10234(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = static_cast<int>((static_cast<unsigned>(row->parameter) << 16) | value);
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRule10234,
                         &parameter, row->mask, 0x1000);
}
}
