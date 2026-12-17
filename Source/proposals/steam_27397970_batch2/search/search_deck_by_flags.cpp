#include "search.hpp"

namespace steam_search
{
extern "C" int searchDeckByFlags(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanDeck(player, row->cardID, row->variant, deckFlagRule,
                    &parameter, row->mask, 0);
}
}
