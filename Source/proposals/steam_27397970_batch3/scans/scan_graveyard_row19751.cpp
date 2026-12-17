#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow19751(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow19751,
                         &parameter, row->mask, 8);
}
}
