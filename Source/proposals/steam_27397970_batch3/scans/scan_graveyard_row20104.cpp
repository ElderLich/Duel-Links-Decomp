#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow20104(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow20104,
                         &parameter, row->mask, 0);
}
}
