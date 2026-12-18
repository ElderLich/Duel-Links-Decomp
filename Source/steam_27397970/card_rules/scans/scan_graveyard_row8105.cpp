#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow8105(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, filterDeckRow7618,
                         &parameter, row->mask, 0);
}
}
