#include "search.hpp"

namespace steam_search
{
extern "C" int searchGraveyardByPair(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, graveyardPairRule,
                         &parameter, row->mask, 0);
}
}
