#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow11287(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow11287,
                         &parameter, row->mask, 0);
}
}
