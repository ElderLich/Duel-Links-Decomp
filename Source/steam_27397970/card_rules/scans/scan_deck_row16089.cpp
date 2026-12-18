#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow16089(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, filterDeckRow16089,
                    &parameter, row->mask, 4);
}
}
