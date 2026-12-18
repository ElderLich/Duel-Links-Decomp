#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow14309(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, filterDeckRow14309,
                    &parameter, row->mask, 0x204);
}
}
