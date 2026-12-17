#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow17626(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, filterDeckRow17626,
                    &parameter, row->mask, 4);
}
}
