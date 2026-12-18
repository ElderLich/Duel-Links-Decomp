#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow12808(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, filterDeckRow12808,
                    &parameter, row->mask, 0);
}
}
