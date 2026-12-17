#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow16823Mode4(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanDeck(player, row->cardID, row->variant, filterDeckRow16823Mode4,
                    &parameter, row->mask, 4);
}
}
