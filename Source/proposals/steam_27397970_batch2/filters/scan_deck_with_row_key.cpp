#include "filters.hpp"

namespace steam_filters
{
extern "C" int scanDeckWithRowKey(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int key = row->parameter == -1 ? value : row->parameter;
    return scanDeck(player, row->cardID, row->variant, row->predicate,
                    &key, row->mask, 0);
}
}
