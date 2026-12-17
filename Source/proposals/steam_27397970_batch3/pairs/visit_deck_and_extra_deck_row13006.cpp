#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitDeckAndExtraDeckRow13006(const SelectionRow* row, int player, int) noexcept
{
    scanDeck(player, row->cardID, row->variant,
             nullptr, nullptr, row->mask, 2);
    return scanExtraDeck(player, row->cardID, row->variant,
                         nullptr, nullptr, row->mask | 0x1000u, 0x80);
}
}
