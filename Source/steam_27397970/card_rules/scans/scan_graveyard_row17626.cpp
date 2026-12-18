#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow17626(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow17626,
                         &parameter, row->mask, 0);
}
}
