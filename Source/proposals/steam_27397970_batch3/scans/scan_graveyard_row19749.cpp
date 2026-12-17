#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow19749(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow19749Mode0,
                         &parameter, row->mask, 0);
}
}
