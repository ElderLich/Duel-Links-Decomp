#include "search.hpp"

namespace steam_search
{
extern "C" int searchGraveyardByCard(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, graveyardCardRule,
                         &parameter, row->mask, 0);
}
}
