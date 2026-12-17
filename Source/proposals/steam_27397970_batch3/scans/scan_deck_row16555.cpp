#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow16555(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, filterDeckRow16555,
                    &parameter, row->mask, 0);
}
}
