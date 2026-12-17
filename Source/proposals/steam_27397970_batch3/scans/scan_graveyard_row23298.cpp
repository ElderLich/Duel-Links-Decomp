#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow23298(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow23298,
                         &parameter, row->mask, 0x6000);
}
}
