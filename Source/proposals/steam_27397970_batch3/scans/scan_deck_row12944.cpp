#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow12944(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, filterDeckRow12944,
                    &parameter, row->mask, 0);
}
}
