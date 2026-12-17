#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow10341(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, matchesLevelMask,
                         &parameter, row->mask, 8);
}
}
