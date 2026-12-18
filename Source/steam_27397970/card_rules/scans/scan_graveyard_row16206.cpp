#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow16206(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow16206,
                         &parameter, row->mask, 8);
}
}
