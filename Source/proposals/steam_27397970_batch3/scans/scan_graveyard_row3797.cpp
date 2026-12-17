#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow3797(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow3797,
                         &parameter, row->mask, 0);
}
}
