#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow11929(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow11929,
                         &parameter, row->mask, 12);
}
}
