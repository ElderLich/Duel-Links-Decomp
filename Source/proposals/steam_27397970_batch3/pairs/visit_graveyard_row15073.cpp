#include "pairs.hpp"

namespace steam_pairs
{
extern "C" int visitGraveyardRow15073(const SelectionRow* row, int player, int) noexcept
{
    scanGraveyard(player, row->cardID, row->variant,
                  nullptr, nullptr, row->mask | 0x120000u, 8);
    return scanGraveyard(player, row->cardID, row->variant,
                         nullptr, nullptr, row->mask, 9);
}
}
