#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow16537(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow16537,
                         &parameter, row->mask, 8);
}
}
