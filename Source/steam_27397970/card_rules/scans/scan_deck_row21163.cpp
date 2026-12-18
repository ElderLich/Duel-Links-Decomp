#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow21163(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, filterDeckRow21163,
                    &parameter, row->mask, 0);
}
}
