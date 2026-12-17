#include "search.hpp"

namespace steam_search
{
extern "C" int searchDeckByPermission(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, deckPermissionRule,
                    &parameter, row->mask, 0);
}
}
