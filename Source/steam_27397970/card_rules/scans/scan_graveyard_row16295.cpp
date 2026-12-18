#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow16295(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow16295,
                         &parameter, row->mask, 12);
}
}
