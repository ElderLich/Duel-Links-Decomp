#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow13965(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, filterDeckRow13965,
                    &parameter, row->mask, 0);
}
}
