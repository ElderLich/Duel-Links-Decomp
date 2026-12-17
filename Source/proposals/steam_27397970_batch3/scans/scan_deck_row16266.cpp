#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow16266(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, filterDeckRow16266,
                    &parameter, row->mask, 0);
}
}
