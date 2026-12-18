#include "scans.hpp"

namespace steam_scans
{
extern "C" int scanGraveyardRow12168(const SelectionRow* row, int player, unsigned short value) noexcept
{
    int parameter = value;
    return scanGraveyard(player, row->cardID, row->variant, filterGraveyardRow12168,
                         &parameter, row->mask, 0x1001);
}
}
