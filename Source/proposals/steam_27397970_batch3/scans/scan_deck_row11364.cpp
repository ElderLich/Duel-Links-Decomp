#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow11364(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, filterDeckRow11364,
                    &parameter, row->mask, 4);
}
}
