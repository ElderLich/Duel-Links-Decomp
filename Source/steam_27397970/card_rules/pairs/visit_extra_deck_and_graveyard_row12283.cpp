#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitExtraDeckAndGraveyardRow12283(const SelectionRow* row, int player, int) noexcept
{
    scanExtraDeck(player, row->cardID, row->variant,
                  nullptr, nullptr, row->mask | 0x1000u, 0x80);
    return scanGraveyard(player, row->cardID, row->variant,
                         nullptr, nullptr, row->mask, 4);
}
}
