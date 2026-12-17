#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow14372(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow14372,
                         &parameter, row->mask, 0x1000);
}
}
