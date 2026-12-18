#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow20289(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanDeck(player, row->cardID, row->variant, filterDeckRow20289,
                    &parameter, row->mask, 0);
}
}
