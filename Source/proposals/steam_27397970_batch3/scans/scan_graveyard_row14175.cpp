#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow14175(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow14175,
                         &parameter, row->mask, 8);
}
}
