#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow15532(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, filterDeckRow15532,
                    &parameter, row->mask, 4);
}
}
