#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow16823Mode0(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanDeck(player, row->cardID, row->variant, filterDeckRow16823Mode0,
                    &parameter, row->mask, 0);
}
}
