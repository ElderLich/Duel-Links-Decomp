#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitDeckAndExtraDeckRow13476(const SelectionRow* row, int player, int) noexcept
{
    scanDeck(player, row->cardID, row->variant,
             nullptr, nullptr, row->mask, 0);
    return scanExtraDeck(player, row->cardID, row->variant,
                         nullptr, nullptr, row->mask, 0);
}
}
