#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow11596(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, filterDeckRow11596,
                    &parameter, row->mask, 0x10);
}
}
