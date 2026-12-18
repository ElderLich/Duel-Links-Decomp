#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitDeckAndGraveyardRow18843(const SelectionRow* row, int player, int) noexcept
{
    scanDeck(player, row->cardID, row->variant,
             filterDeckRow17825, nullptr, row->mask, 0x80);
    return scanGraveyard(player, row->cardID, row->variant,
                         filterDeckRow17825, nullptr, row->mask, 0x8004);
}
}
