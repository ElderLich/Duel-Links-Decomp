#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow22559(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow22559,
                         &parameter, row->mask, 12);
}
}
