#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanDeckRow12978(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanDeck(player, row->cardID, row->variant, filterDeckRow12978,
                    &parameter, row->mask, 0);
}
}
