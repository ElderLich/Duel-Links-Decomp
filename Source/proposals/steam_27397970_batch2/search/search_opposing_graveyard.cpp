#include "search.hpp"

namespace steam_search
{
extern "C" int searchOpposingGraveyard(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = row->parameter == -1 ? value : row->parameter;
    return scanGraveyard(player, row->cardID, row->variant, row->predicate,
                         &parameter, row->mask, 0x1001);
}
}
