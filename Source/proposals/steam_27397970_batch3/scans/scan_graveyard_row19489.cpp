#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow19489(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow19489Mode0,
                         &parameter, row->mask, 0);
}
}
