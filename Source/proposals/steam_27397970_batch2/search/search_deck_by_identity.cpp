#include "search.hpp"

namespace steam_search
{
extern "C" int searchDeckByIdentity(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, deckIdentityRule,
                    &parameter, row->mask, 0);
}
}
