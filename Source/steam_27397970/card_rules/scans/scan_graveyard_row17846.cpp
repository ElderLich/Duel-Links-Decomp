#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow17846(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow17846,
                         &parameter, row->mask, 1);
}
}
