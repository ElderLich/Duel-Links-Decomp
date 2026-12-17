#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow18791(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanDeck(player, row->cardID, row->variant, filterDeckRow18791,
                    &parameter, row->mask, 0);
}
}
