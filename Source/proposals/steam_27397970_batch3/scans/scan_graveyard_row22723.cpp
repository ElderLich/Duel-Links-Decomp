#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow22723(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow22723,
                         &parameter, row->mask, 0x1000);
}
}
