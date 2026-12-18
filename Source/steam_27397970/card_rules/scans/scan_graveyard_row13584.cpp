#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow13584(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow13584,
                         &parameter, row->mask, 0);
}
}
