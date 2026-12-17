#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow16155(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow16155,
                         &parameter, row->mask, 0x2000);
}
}
