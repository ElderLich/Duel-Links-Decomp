#include "search.hpp"

namespace steam_search
{
extern "C" int searchBanishedMode68(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = row->parameter == -1 ? value : row->parameter;
    return scanBanished(player, row->cardID, row->variant, row->predicate,
                        &parameter, row->mask, 68);
}
}
