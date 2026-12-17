#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow9341(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, filterDeckRow9341,
                    &parameter, row->mask, 4);
}
}
