#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow11035(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow11035,
                         &parameter, row->mask, 8);
}
}
