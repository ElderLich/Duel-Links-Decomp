#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow13155(const SelectionRow* row, int player, int parameter) noexcept
{
    return scanGraveyard(player, row->cardID, row->variant, matchesLevelMask,
                         &parameter, row->mask, 0x1000);
}
}
