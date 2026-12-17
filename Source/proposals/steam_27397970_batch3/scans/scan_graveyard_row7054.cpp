#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow7054(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow7054,
                         &parameter, row->mask, 0);
}
}
