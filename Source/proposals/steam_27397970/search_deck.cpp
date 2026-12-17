#include "steam_callbacks.hpp"

namespace steam_callbacks
{
extern "C" int searchDeck(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int key = row->parameter == -1 ? value : row->parameter;
    return scanDeck(player, row->cardID, row->variant, row->predicate,
                    &key, row->mask, 4);
}
}
