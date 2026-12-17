#include "rules.hpp"

namespace steam_rules
{
extern "C" int applyGraveyardRule6644(const SelectionRow* row, int player, unsigned short fallback) noexcept
{
    int parameter = row->parameter == -1 ? fallback : row->parameter;
    return scanGraveyard(player, row->cardID, row->variant, row->predicate,
                         &parameter, row->mask, 0x41);
}
}
