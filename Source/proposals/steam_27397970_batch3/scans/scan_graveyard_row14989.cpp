#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow14989(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow14989,
                         &parameter, row->mask, 8);
}
}
